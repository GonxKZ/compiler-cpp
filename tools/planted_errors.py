"""Check that the tests notice mistakes in the code.

Each tests/<module>/planted_errors.json lists mistakes, one line each, in the code
of that module. This program copies the tree into build/planted, makes one mistake
at a time in the copy, builds it and runs the tests of the module. If they all pass,
nobody would notice that mistake: the program says so and ends with 1.

    python3 tools/planted_errors.py          every module
    python3 tools/planted_errors.py abi      only the modules named
"""

# pyright: strict

from __future__ import annotations

import argparse
import json
import shutil
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path
from xml.etree import ElementTree

ROOT = Path(__file__).resolve().parent.parent
TREE = ROOT / "build" / "planted" / "tree"
BUILD = ROOT / "build" / "planted" / "build"


@dataclass(frozen=True)
class PlantedError:
    """One entry of a planted_errors.json file."""

    name: str
    file: str
    search: str
    replace: str


def run(*command: str | Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(command, capture_output=True, text=True, check=False)


def run_or_exit(*command: str | Path) -> None:
    result = run(*command)
    if result.returncode != 0:
        sys.exit(f"{result.stdout}{result.stderr}\nThe tree does not build as it is")


def failed_tests(module: str) -> list[str]:
    """Run the tests of a module and return the names of the ones that fail."""
    report = BUILD / "planted-errors.xml"
    # The limit is there because a mistake can also leave a test running forever.
    chosen = ["--tests-regex", rf"^{module}\.", "--timeout", "60"]
    run("ctest", "--test-dir", BUILD, *chosen, "--output-junit", report)
    cases = list(ElementTree.parse(report).iter("testcase"))
    if not cases:
        sys.exit(f"CTest has no test called {module}.*")
    return [case.get("name", "") for case in cases if case.find("failure") is not None]


def verdict(module: str, error: PlantedError) -> tuple[bool, str]:
    """Make one mistake in the copy and tell whether a test notices it."""
    path = TREE / error.file
    text = path.read_text(encoding="utf-8")
    if text.count(error.search) != 1:
        return False, "OUT OF DATE, see the test planted.current"

    path.write_text(text.replace(error.search, error.replace), encoding="utf-8")
    try:
        if run("cmake", "--build", BUILD).returncode != 0:
            return False, "DOES NOT BUILD, so it proves nothing"
        failed = failed_tests(module)
    finally:
        path.write_text(text, encoding="utf-8")
    return bool(failed), f"noticed by {failed[0]}" if failed else "NOT NOTICED"


def main() -> int:
    found = ROOT.glob("tests/*/planted_errors.json")
    lists = {path.parent.name: path for path in sorted(found)}

    parser = argparse.ArgumentParser(description=(__doc__ or "").splitlines()[0])
    parser.add_argument("modules", nargs="*", metavar="module", help=", ".join(lists))
    modules: list[str] = parser.parse_args().modules or list(lists)
    for module in modules:
        if module not in lists:
            parser.error(f"there is no tests/{module}/planted_errors.json")

    def skip(folder: str, names: list[str]) -> list[str]:
        # The hidden ones also inside tools/, where uv leaves its environment.
        hidden = [name for name in names if name.startswith(".")]
        return [*hidden, "build"] if Path(folder) == ROOT else hidden

    shutil.rmtree(TREE.parent, ignore_errors=True)
    # Links stay links: compile_commands.json, for clangd, points to nothing until its
    # preset is built.
    shutil.copytree(ROOT, TREE, symlinks=True, ignore=skip)
    # Without the preset dev: a deleted line can leave an unused variable, and that
    # warning must not stop the build.
    debug = ["-D", "CMAKE_BUILD_TYPE=Debug"]
    run_or_exit("cmake", "-S", TREE, "-B", BUILD, "-G", "Ninja", *debug)
    run_or_exit("cmake", "--build", BUILD)

    results: list[bool] = []
    for module in modules:
        if failed := failed_tests(module):
            sys.exit(f"These tests fail without any mistake: {', '.join(failed)}")
        for entry in json.loads(lists[module].read_text(encoding="utf-8")):
            error = PlantedError(**entry)
            noticed, explanation = verdict(module, error)
            print(f"{module}: {error.name}: {explanation}", flush=True)
            results.append(noticed)

    print(f"{sum(results)} of {len(results)} planted errors noticed")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
