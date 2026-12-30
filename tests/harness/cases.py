"""The programs of tests/programs, tests/errors and tests/unsupported.

Each one is a .cpp file, or a folder with a main.cpp and the files that it needs. The comment
that opens it, its header, says first what it is for and then what has to happen with it:

    // Dividing negative numbers truncates toward zero.
    //
    // rows: N1-06, N1-12
    // options: -D LIMIT=10 -I include
    // arguments: one "two words"
    // exit: 3
    // output:
    //   -7 / 2 = -3

The rows are the ones of docs/alcance.md. Without exit, the program ends with 0, and without
output, it writes nothing. In tests/errors, the header has the place of each error, and the
code and the text that this compiler gives it, if they matter. In tests/unsupported, the line
that has to be rejected and the name of what it uses, one of docs/alcance.md:

    // error: 5:12 [E3001] «y» no está declarado
    // unsupported: 5 [E2001] plantillas
"""

from __future__ import annotations

import re
import shlex
from collections.abc import Iterable
from dataclasses import dataclass, replace
from pathlib import Path

FIELDS = {
    "programs": ("rows", "options", "arguments", "exit"),
    "errors": ("options", "error"),
    "unsupported": ("options", "unsupported"),
}
OUTPUT = "// output:"
ROWS = re.compile(r"N\d-\d\d(?:, N\d-\d\d)*")
ERROR = re.compile(
    r"(?:(?P<file>[^:\s]+):)?(?P<line>\d+):(?P<column>\d+)"
    r"(?: \[(?P<code>E\d{4})\](?: (?P<text>.+))?)?"
)
UNSUPPORTED = re.compile(r"(?P<line>\d+)(?: \[(?P<code>E\d{4})\])? (?P<text>.+)")


class HarnessError(Exception):
    """Nothing can be checked until somebody corrects a header, a list or a command."""


@dataclass(frozen=True)
class Diagnostic:
    """An error of a compiler. What is None does not matter; without file, it is in main.cpp."""

    line: int
    column: int | None = None
    code: str | None = None
    text: str | None = None
    file: str | None = None

    def __str__(self) -> str:
        place = ":".join(str(part) for part in (self.file, self.line, self.column) if part)
        code = f" [{self.code}]" if self.code else ""
        return place + code + (f" {self.text}" if self.text else "")


@dataclass(frozen=True)
class Case:
    """A program and what has to happen with it. Each folder fills in the fields that it uses."""

    name: str
    main: Path
    sources: tuple[Path, ...]
    options: tuple[str, ...] = ()
    rows: tuple[str, ...] = ()
    arguments: tuple[str, ...] = ()
    exit_code: int = 0
    output: str = ""
    errors: tuple[Diagnostic, ...] = ()
    unsupported: Diagnostic | None = None


def load(folder: Path) -> list[Case]:
    """Read the programs of a folder, whose name says which fields their headers have."""
    found: list[Case] = []
    for path in sorted(folder.iterdir()):
        if path.is_dir():
            main = path / "main.cpp"
            if not main.exists():
                raise HarnessError(f"{path}: a folder is a program if it has a main.cpp")
            others = sorted(set(path.glob("*.cpp")) - {main})
            found.append(_read(Case(path.name, main, (main, *others)), folder.name))
        elif path.suffix == ".cpp":
            found.append(_read(Case(path.stem, path, (path,)), folder.name))
        elif path.name != "pending.txt":
            raise HarnessError(f"{path}: it is neither a .cpp nor a folder with a main.cpp")
    if not found:
        raise HarnessError(f"{folder}: there are no programs")
    return found


def pending(folder: Path, cases: Iterable[Case]) -> frozenset[str]:
    """Return the names in pending.txt: the programs that this compiler does not get right yet."""
    path = folder / "pending.txt"
    if not path.exists():
        return frozenset()
    lines = path.read_text(encoding="utf-8").splitlines()
    names = frozenset(line for line in lines if line and not line.startswith("#"))
    unknown = names - {case.name for case in cases}
    if unknown:
        raise HarnessError(f"{path}: there is no program called {', '.join(sorted(unknown))}")
    return names


def write_result(case: Case, exit_code: int, output: str) -> None:
    """Write in the header how a program has ended and what it has written."""
    lines = [f"// exit: {exit_code}"] if exit_code else []
    if output:
        *whole, rest = output.split("\n")
        if rest or any(line != line.rstrip() for line in whole):
            raise HarnessError(
                f"{case.main}: no line of the output can end with a space or without a line feed"
            )
        lines += [OUTPUT, *(f"//   {line}".rstrip() for line in whole)]
    _rewrite(case.main, "exit", lines)


def write_errors(case: Case, errors: Iterable[Diagnostic]) -> None:
    """Write in the header where the errors are. One that does not move keeps its code."""
    known = {(error.file, error.line, error.column): error for error in case.errors}
    kept = [known.get((error.file, error.line, error.column), error) for error in errors]
    # The program goes down when its header grows, and its errors with it.
    moved = len(kept) - len(case.errors)
    kept = [error if error.file else replace(error, line=error.line + moved) for error in kept]
    _rewrite(case.main, "error", [f"// error: {replace(e, text=e.code and e.text)}" for e in kept])


def _header(text: str) -> list[str]:
    lines = text.splitlines()
    return lines[: next((i for i, line in enumerate(lines) if line[:2] != "//"), len(lines))]


def _rewrite(path: Path, field: str, new: list[str]) -> None:
    """Replace a field of a header, and the output that comes after it, with other lines."""
    text = path.read_bytes().decode()
    old = _header(text)
    kept = old[: old.index(OUTPUT)] if OUTPUT in old else old
    kept = [line for line in kept if not line.startswith(f"// {field}:")]
    body = text.split("\n", len(old))[len(old) :]
    path.write_bytes("\n".join([*kept, *new, *body]).encode())


def _read(case: Case, folder: str) -> Case:
    """Fill in a case with what the header of its main file says."""
    header = _header(case.main.read_text(encoding="utf-8"))
    output: list[str] = []
    if folder == "programs" and OUTPUT in header:
        start = header.index(OUTPUT)
        header, output = header[:start], header[start + 1 :]

    fields: dict[str, list[str]] = {}
    described = False
    for number, line in enumerate(header, start=1):
        name, _, value = line[2:].strip().partition(":")
        if name in FIELDS[folder]:
            fields.setdefault(name, []).append(value.strip())
        elif fields:
            raise HarnessError(f"{case.main}:{number}: this is not a field of the header: {line}")
        else:
            described = described or bool(name)
    if not described:
        raise HarnessError(f"{case.main}: the header has to start by saying what it is for")

    for line in output:
        if line != "//" and not line.startswith("//   "):
            raise HarnessError(f"{case.main}: a line of the output needs three spaces: {line}")
    required = FIELDS[folder][0 if folder == "programs" else -1]
    if required not in fields:
        raise HarnessError(f"{case.main}: the header needs the field {required}")
    try:
        return _with_fields(replace(case, output="".join(f"{o[5:]}\n" for o in output)), fields)
    except ValueError as error:
        raise HarnessError(f"{case.main}: {error}") from error


def _options(value: str, folder: Path) -> tuple[str, ...]:
    """Read the options of a compiler. The folders of -I start from the one of the program."""
    words = shlex.split(value)
    if len(words) % 2 or not {"-I", "-D", "-U"}.issuperset(words[::2]):
        raise ValueError(f"only -I, -D and -U, with a space before their value: {value}")
    pairs = zip(words[::2], words[1::2], strict=True)
    return tuple(x for o, value in pairs for x in (o, str(folder / value) if o == "-I" else value))


def _with_fields(case: Case, fields: dict[str, list[str]]) -> Case:
    errors = tuple(_diagnostic(ERROR, value) for value in fields.pop("error", []))
    if repeated := [name for name, values in fields.items() if len(values) > 1]:
        raise ValueError(f"the field {repeated[0]} is there twice")
    single = {name: values[0] for name, values in fields.items()}

    rows = single.get("rows")
    if rows is not None and not ROWS.fullmatch(rows):
        raise ValueError(f"these are not rows separated by commas: {rows}")
    exit_code = single.get("exit", "0")
    if not re.fullmatch(r"\d+", exit_code) or int(exit_code) not in range(256):
        raise ValueError(f"an exit code goes from 0 to 255: {exit_code}")
    unsupported = single.get("unsupported")
    return replace(
        case,
        options=_options(single.get("options", ""), case.main.parent),
        rows=tuple(rows.split(", ")) if rows else (),
        arguments=tuple(shlex.split(single.get("arguments", ""))),
        exit_code=int(exit_code),
        errors=errors,
        unsupported=_diagnostic(UNSUPPORTED, unsupported) if unsupported is not None else None,
    )


def _diagnostic(pattern: re.Pattern[str], value: str) -> Diagnostic:
    match = pattern.fullmatch(value)
    if not match:
        raise ValueError(f"this does not say where the error is: {value}")
    parts = match.groupdict()
    column = parts.get("column")
    return Diagnostic(
        int(parts["line"]),
        int(column) if column else None,
        parts["code"],
        parts["text"],
        parts.get("file"),
    )
