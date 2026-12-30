"""Check that a compiler does what the headers of the programs say.

run.py programs                      with this compiler
run.py programs --with clang         with Clang, which says what is right
run.py programs factorial --with cl  only one of them, with the compiler of Microsoft
run.py programs --with ubsan         with Clang, stopping at undefined behaviour
run.py errors --with clang --update  write in the headers what Clang does
"""

from __future__ import annotations

import argparse
import difflib
import io
import os
import re
import sys
import tempfile
from collections.abc import Callable, Collection, Iterable, Mapping
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
from pathlib import Path

import cases
import toolchains
from cases import Case, Diagnostic, HarnessError
from toolchains import THIS, Result, Toolchain

ROOT = Path(__file__).resolve().parent.parent.parent
ERROR = re.compile(
    r"^(?P<file>.+):(?P<line>\d+):(?P<column>\d+): (?:fatal )?error: "
    r"(?P<text>.*?)(?: \[(?P<code>E\d{4})\])?$",
    re.MULTILINE,
)
UNSUPPORTED = "característica no admitida: "
MAX_DETAILS = 40


class MismatchError(Exception):
    """A program does not do what its header says."""

    def __init__(self, problem: str, details: str = "") -> None:
        super().__init__(problem)
        self.details = details


def compile_file(case: Case, source: Path, toolchain: Toolchain, folder: Path) -> Path:
    """Compile one of the files of a program and return its object."""
    output = folder / f"{source.stem}.obj"
    result = toolchain.compile(source, case.options, output)
    if result.problem or result.code != 0:
        said = _said(result)
        # The warnings that come before the first error can be many, and they would hide it.
        first = re.search(r"^.* error\b", said, re.MULTILINE)
        said = said[first.start() :] if first and not result.problem else said
        raise MismatchError("it does not compile", said + _left_behind(output))
    if not output.exists():
        raise MismatchError(f"there is no {output.name}, although the compiler ends with 0")
    return output


def build(case: Case, toolchain: Toolchain, folder: Path) -> Path:
    """Compile and link a program and return the .exe."""
    objects = [compile_file(case, source, toolchain, folder) for source in case.sources]
    program = folder / f"{case.name}.exe"
    result = toolchain.link(objects, program)
    if result.problem or result.code != 0:
        raise MismatchError("it does not link", _said(result))
    return program


def execute(case: Case, program: Path, toolchain: Toolchain) -> Result:
    result = toolchain.run(program, case.arguments)
    if result.problem:
        raise MismatchError(result.problem, _said(result))
    return result


def reject(case: Case, toolchain: Toolchain, folder: Path) -> list[Diagnostic]:
    """Check that a compiler rejects a program and return the errors that it gives."""
    output = folder / f"{case.main.stem}.obj"
    result = toolchain.compile(case.main, case.options, output)
    expected = 2 if toolchain.name == "cl" else 1
    if result.problem:
        raise MismatchError(result.problem, _said(result))
    if result.code == 0:
        raise MismatchError("it compiles")
    if result.code != expected or output.exists():
        problem = f"the compiler ends with {_code(result.code)} instead of {expected}"
        if result.code == expected:
            problem = "it is rejected, but not as it should"
        raise MismatchError(problem, _said(result) + _left_behind(output))
    found = [
        Diagnostic(
            int(match["line"]),
            int(match["column"]),
            match["code"],
            match["text"],
            None if Path(match["file"]).name == case.main.name else Path(match["file"]).name,
        )
        for match in ERROR.finditer(result.errors)
    ]
    if toolchain.name == THIS:
        return found
    # Clang often says a second thing about the same mistake.
    first: dict[str, Diagnostic] = {}
    for error in found:
        first.setdefault(f"{error.file}:{error.line}:{error.column}", error)
    return list(first.values())


def judge_program(case: Case, toolchain: Toolchain, folder: Path) -> None:
    program = build(case, toolchain, folder)
    if toolchain.runner is None:
        return
    result = execute(case, program, toolchain)
    problems: list[str] = []
    if result.output != case.output:
        problems.append("another output")
    if result.code != case.exit_code:
        problems.append(f"it ends with {_code(result.code)} instead of {case.exit_code}")
    if problems:
        details = difference(case.output, result.output) + result.errors
        raise MismatchError(" and ".join(problems), details)


def judge_error(case: Case, toolchain: Toolchain, folder: Path) -> None:
    found = reject(case, toolchain, folder)
    # The places are the ones of Clang. MSVC sees some of the errors in another one.
    if toolchain.name == "cl":
        return
    if len(found) != len(case.errors) or not all(map(_is_expected, found, case.errors)):
        raise MismatchError("other errors", difference(_lines(case.errors), _lines(found)))


def judge_unsupported(case: Case, toolchain: Toolchain, folder: Path) -> None:
    if toolchain.name != THIS:
        compile_file(case, case.main, toolchain, folder)
        return
    assert case.unsupported is not None
    expected = replace(case.unsupported, text=f"{UNSUPPORTED}{case.unsupported.text}")
    found = reject(case, toolchain, folder)
    if not any(_is_expected(error, expected) for error in found):
        raise MismatchError("other errors", difference(_lines([expected]), _lines(found)))


JUDGES = {"programs": judge_program, "errors": judge_error, "unsupported": judge_unsupported}


def rewrite(case: Case, toolchain: Toolchain, folder: Path) -> None:
    """Write in the header of a program what the compiler does with it."""
    if case.errors:
        cases.write_errors(case, reject(case, toolchain, folder))
    else:
        result = execute(case, build(case, toolchain, folder), toolchain)
        cases.write_result(case, result.code, result.output)


def check(
    folder: Path,
    toolchain: Toolchain,
    work: Path,
    names: Collection[str] = (),
    *,
    update: bool = False,
) -> bool:
    """Judge the programs of a folder, or only some, and tell whether they are all right."""
    found = cases.load(folder)
    pending = cases.pending(folder, found) if toolchain.name == THIS else frozenset[str]()
    if unknown := set(names) - {case.name for case in found}:
        raise HarnessError(f"{folder}: there is no program called {', '.join(sorted(unknown))}")
    runs = toolchain.runner is not None or folder.name != "programs"
    if update and not (runs and toolchain.name == "clang" and folder.name != "unsupported"):
        raise HarnessError("What is written is what Clang does, and the programs have to run")
    judge = rewrite if update else JUDGES[folder.name]

    def problem(case: Case) -> MismatchError | None:
        own = work / case.name
        own.mkdir(parents=True, exist_ok=True)
        try:
            judge(case, toolchain, own)
        except MismatchError as error:
            return error
        return None

    chosen = [case for case in found if not names or case.name in names]
    judged = zip(chosen, several(problem, chosen), strict=True)
    problems = {case.name: error for case, error in judged}
    return report(f"{folder.name} with {toolchain.name}", problems, pending, runs=runs)


def several[T, R](function: Callable[[T], R], items: Iterable[T]) -> list[R]:
    """Call a function with each item, as many at a time as the computer can."""
    jobs = int(os.environ.get("CMAKE_BUILD_PARALLEL_LEVEL") or os.cpu_count() or 1)
    with ThreadPoolExecutor(jobs) as pool:
        return list(pool.map(function, items))


def report(
    title: str,
    problems: Mapping[str, MismatchError | None],
    pending: Collection[str] = (),
    *,
    runs: bool,
) -> bool:
    """Write what is wrong and how many are right, and tell whether nothing is wrong."""
    wrong = {name: error for name, error in problems.items() if error and name not in pending}
    ready = [name for name, error in problems.items() if name in pending and runs and not error]
    waiting = sum(name in pending for name in problems) - len(ready)
    if waiting == len(problems):
        # CTest looks for this at the beginning. A test that checks nothing has not passed.
        print(f"Skipped: {title}: all are in pending.txt")
    for name, error in wrong.items():
        print(f"{name}: {error}")
        details = error.details.splitlines()
        if len(details) > MAX_DETAILS:
            details[MAX_DETAILS:] = [f"… and {len(details) - MAX_DETAILS} lines more"]
        print(*(f"    {line}\n" for line in details), sep="", end="")
    for name in ready:
        print(f"warning: {name} is already right: take it out of pending.txt")
    if not runs:
        print("They have not been run: this computer needs Wine for that")
    right = len(problems) - len(wrong) - waiting
    print(f"{title}: {right} right, {len(wrong)} wrong, {waiting} pending")
    return not wrong


def _is_expected(found: Diagnostic, expected: Diagnostic) -> bool:
    """Tell whether an error is the one of a header. What the header omits does not matter."""
    # What is not supported can be in the place of the mistake without being the mistake.
    if expected.text is None and found.text and found.text.startswith(UNSUPPORTED):
        return False
    return (found.file, found.line) == (expected.file, expected.line) and all(
        wanted is None or wanted == given
        for wanted, given in (
            (expected.column, found.column),
            (expected.code, found.code),
            (expected.text, found.text),
        )
    )


def _said(result: Result) -> str:
    return "\n".join(filter(None, (result.problem, result.output, result.errors)))


def _left_behind(output: Path) -> str:
    return f"\nIt leaves {output.name}, although it has failed" if output.exists() else ""


def _lines(errors: Iterable[Diagnostic]) -> str:
    return "".join(f"{error}\n" for error in errors)


def _code(code: int) -> str:
    # When a program breaks, Windows gives a number that everybody writes in hexadecimal.
    return str(code) if code in range(-255, 256) else hex(code)


def difference(expected: str, given: str) -> str:
    """Return the lines that are only in one of two texts, and the ones around them."""
    before, after = (
        f"{text} (without a line feed)\n" if text and not text.endswith("\n") else text
        for text in (expected, given)
    )
    lines = difflib.unified_diff(before.splitlines(keepends=True), after.splitlines(keepends=True))
    # The first three are for the names of two files, which these texts do not have.
    return "".join(list(lines)[3:])


def launch(
    documentation: str | None,
    parser: argparse.ArgumentParser,
    check: Callable[[argparse.Namespace, Path], bool],
) -> int:
    """Read the options of a script and run its check with a folder for what it compiles."""
    parser.description, _, parser.epilog = (documentation or "").partition("\n")
    parser.formatter_class = argparse.RawDescriptionHelpFormatter
    parser.add_argument(
        "--build",
        type=Path,
        default=ROOT / "build" / "dev",
        help="the folder where the project has been built, build/dev by default",
    )
    parser.add_argument(
        "--keep", type=Path, metavar="folder", help="leave the objects and the programs there"
    )
    options = parser.parse_args()
    # On Windows, what does not go to a terminal is not UTF-8 unless somebody says so.
    for stream in (sys.stdout, sys.stderr):
        if isinstance(stream, io.TextIOWrapper):
            stream.reconfigure(encoding="utf-8")
    try:
        with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as temporary:
            return 0 if check(options, (options.keep or Path(temporary)).resolve()) else 1
    except HarnessError as error:
        sys.exit(str(error))


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("folder", choices=JUDGES)
    parser.add_argument("names", nargs="*", metavar="program", help="all of them by default")
    parser.add_argument(
        "--with",
        dest="compiler",
        choices=toolchains.NAMES,
        default=THIS,
        help="the compiler, %(default)s by default",
    )
    parser.add_argument("--update", action="store_true", help="write what Clang does")

    def check_folder(options: argparse.Namespace, work: Path) -> bool:
        toolchain = toolchains.load(options.build, options.compiler)
        folder = ROOT / "tests" / options.folder
        return check(folder, toolchain, work, options.names, update=options.update)

    return launch(__doc__, parser, check_folder)


if __name__ == "__main__":
    sys.exit(main())
