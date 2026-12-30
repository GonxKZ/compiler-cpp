"""Check the format, the style and the types of the code, as the CI does.

    CXX=clang++-21 cmake --preset dev
    uv run --project tools tools/lint.py                      everything
    uv run --project tools tools/lint.py --since origin/main  less work for clang-tidy
    uv run --project tools tools/lint.py --fix                rewrite what can be rewritten

The preset leaves in build/dev which C++ files the project builds, and how. Only Clang builds
all of them: with another compiler, the fuzz tests are left out and clang-tidy cannot analyse
them. The ones in cmake/unbuilt.txt are not checked.
"""

from __future__ import annotations

import argparse
import json
import os
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from itertools import repeat
from pathlib import Path
from typing import TypedDict

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "dev"
# The programs of tools/uv.lock are next to this Python.
PROGRAMS = Path(sys.executable).parent


class Compilation(TypedDict):
    """One entry of compile_commands.json."""

    directory: str
    command: str
    file: str


def run(program: str, *arguments: str) -> bool:
    """Run one of the programs on the repository and tell whether it accepts it."""
    print("==", program, *arguments[:2], flush=True)
    return subprocess.run([PROGRAMS / program, *arguments], cwd=ROOT, check=False).returncode == 0


def output(command: list[str], folder: str | Path) -> str:
    result = subprocess.run(command, cwd=folder, stdout=subprocess.PIPE, text=True, check=False)
    if result.returncode != 0:
        sys.exit(f"This command has failed: {shlex.join(command)}")
    return result.stdout


def changed_files(since: str) -> list[str]:
    changed = output(["git", "diff", "--name-only", "-z", "--merge-base", since], ROOT)
    new = output(["git", "ls-files", "--others", "--exclude-standard", "-z"], ROOT)
    return (changed + new).split("\0")[:-1]


def affects_every_file(name: str) -> bool:
    """Tell whether a change in this file can bring warnings to the ones that are the same."""
    settings = {
        ".github/workflows/ci.yml",
        "CMakePresets.json",
        "tools/lint.py",
        "tools/uv.lock",
    }
    path = Path(name)
    return (
        name in settings
        or name.startswith("cmake/")
        # In any folder: its libraries say how to compile what uses them.
        or path.name in {".clang-tidy", "CMakeLists.txt"}
        # A template: what CMake makes from it does not say where it comes from.
        or path.suffix == ".in"
    )


def reads(compilation: Compilation, files: set[Path]) -> bool:
    """Tell whether a compilation reads any of the files, on its own or by including it."""
    command = shlex.split(compilation["command"])
    # Instead of compiling to a file, it writes the names of the files that it reads.
    command[command.index("-c")] = "-MM"
    position = command.index("-o")
    del command[position : position + 2]
    folder = compilation["directory"]
    names = output(command, folder).replace("\\\n", " ").split()
    return any(Path(folder, name).resolve() in files for name in names)


def not_compiled(sources: list[str], entries: list[Compilation]) -> list[str]:
    """Return the sources that nothing compiles, which clang-tidy does not know how to read."""
    compiled = {Path(entry["directory"], entry["file"]).resolve() for entry in entries}
    return [
        name
        for name in sources
        if not name.endswith(".h") and (ROOT / name).resolve() not in compiled
    ]


def clang_tidy(sources: list[str], since: str | None) -> bool:
    """Analyse every C++ file, or only what has changed since a commit."""
    text = (BUILD / "compile_commands.json").read_text(encoding="utf-8")
    entries: list[Compilation] = json.loads(text)
    ours = [entry for entry in entries if "_deps" not in Path(entry["file"]).parts]
    missing = not_compiled(sources, ours)
    if missing:
        print("== clang-tidy cannot analyse what build/dev does not compile:", *missing)
        print("Configure it with Clang: CXX=clang++-21 cmake --preset dev --fresh", flush=True)

    def check(entry: Compilation) -> bool:
        command = [PROGRAMS / "clang-tidy", "--quiet", "-p", BUILD, entry["file"]]
        result = subprocess.run(command, capture_output=True, text=True, check=False)
        if result.returncode != 0:
            print(result.stdout, result.stderr, flush=True)
        return result.returncode == 0

    jobs = int(os.environ.get("CMAKE_BUILD_PARALLEL_LEVEL") or os.cpu_count() or 1)
    with ThreadPoolExecutor(jobs) as pool:
        chosen = ours
        # Not on Windows, because cl.exe has no option like -MM.
        if since and os.name != "nt":
            changed = changed_files(since)
            if not any(map(affects_every_file, changed)):
                files = {ROOT / name for name in changed}
                affected = pool.map(reads, ours, repeat(files))
                chosen = [entry for entry, yes in zip(ours, affected, strict=True) if yes]
        print(f"== clang-tidy: {len(chosen)} of {len(ours)} files", flush=True)
        return all(list(pool.map(check, chosen))) and not missing


def main() -> int:
    parser = argparse.ArgumentParser(description=(__doc__ or "").splitlines()[0])
    parser.add_argument(
        "--since",
        metavar="commit",
        help="run clang-tidy only on what has changed since a commit and on what includes it",
    )
    parser.add_argument("--fix", action="store_true", help="correct what clang-format and Ruff can")
    options = parser.parse_args()

    sources = BUILD / "registered-sources.txt"
    if not sources.exists():
        parser.error("the project is not configured yet: cmake --preset dev")
    names = sources.read_text(encoding="utf-8").splitlines()

    results = {
        "clang-format": run("clang-format", "-Werror", "-i" if options.fix else "-n", *names),
        "ruff format": run("ruff", "format", *([] if options.fix else ["--diff"])),
        "ruff check": run("ruff", "check", "--fix" if options.fix else "--no-fix"),
        "pyright": run("pyright"),
        "tests of the tools": run("python", "-m", "unittest", "discover", "tools"),
        "clang-tidy": clang_tidy(names, options.since),
    }
    failed = [name for name, passed in results.items() if not passed]
    print("Failed: " + ", ".join(failed) if failed else "Nothing to correct")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
