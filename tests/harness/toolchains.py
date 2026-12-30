"""The compilers that the harness knows, and how each one compiles, links and runs a program."""

from __future__ import annotations

import json
import os
import subprocess
import time
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path
from tempfile import TemporaryFile

from cases import HarnessError

THIS = "cpp20-compiler"
# Without an MSVC to imitate, Clang takes the type sizes and the calls of the target. The
# warnings are the ones about code whose result nobody can rely on.
CLANG = (
    "--target=x86_64-pc-windows-msvc",
    "-std=c++20",
    "-pedantic-errors",
    # They look like mistakes, but C++ allows a comment that goes on in the next line and a < b < c.
    "-Wno-comment",
    "-Wno-parentheses",
    "-ferror-limit=0",
    *(
        f"-Werror={warning}"
        for warning in (
            "array-bounds",
            "conditional-uninitialized",
            "division-by-zero",
            "format",
            "integer-overflow",
            "return-type",
            "shift-count-overflow",
            "uninitialized",
            "unsequenced",
        )
    ),
)
# Without /Zc:preprocessor, cl.exe has no __VA_OPT__.
MSVC = ("/nologo", "/std:c++20", "/permissive-", "/utf-8", "/Zc:preprocessor")
# What each name stands for: the options of its compiler.
NAMES = {
    THIS: (),
    "clang": CLANG,
    # Undefined behaviour stops the program. The optimizer changes what the rest of the
    # mistakes do, such as reading a variable that has no value yet.
    "ubsan": (*CLANG, "-O2", "-fsanitize=undefined", "-fsanitize-trap=undefined"),
    "cl": MSVC,
}
MAX_OUTPUT = 1_000_000


@dataclass(frozen=True)
class Result:
    """What a command has done. If it had to be stopped, the problem says why."""

    code: int
    output: str
    errors: str
    problem: str = ""


@dataclass(frozen=True)
class Toolchain:
    """A compiler, the linker of its objects and what runs the program.

    Without a runner, this computer cannot run it. With an empty one, it can on its own.
    """

    name: str
    compiler: tuple[str, ...]
    linker: tuple[str, ...]
    libraries: tuple[str, ...] = ()
    runner: tuple[str, ...] | None = ()
    timeout: float = 60

    def compile(self, source: Path, options: Sequence[str], output: Path) -> Result:
        output.unlink(missing_ok=True)
        if self.name == "cl":
            files = ("/c", str(source), f"/Fo{output}")
        else:
            files = ("-c", str(source), "-o", str(output))
        return self._execute([*self.compiler, *files, *options], output.parent)

    def link(self, objects: Sequence[Path], output: Path) -> Result:
        if not self.linker:
            raise HarnessError("Linking needs lld-link and what it builds in runtime/")
        files = (f"/out:{output}", *map(str, objects))
        return self._execute([*self.linker, *files, *self.libraries], output.parent)

    def run(self, program: Path, arguments: Sequence[str]) -> Result:
        assert self.runner is not None
        return self._execute([*self.runner, str(program), *arguments], program.parent)

    def _execute(self, command: Sequence[str], folder: Path) -> Result:
        """Run a command, and stop it if it takes too long or if it writes without end."""
        end = time.monotonic() + self.timeout
        problem = ""
        # They are files and not pipes because Wine leaves programs that keep a pipe open.
        with TemporaryFile() as output, TemporaryFile() as errors:
            process = subprocess.Popen(
                command, cwd=folder, stdin=subprocess.DEVNULL, stdout=output, stderr=errors
            )
            while not problem:
                try:
                    process.wait(0.1)
                    break
                except subprocess.TimeoutExpired:
                    if time.monotonic() > end:
                        problem = f"it has not ended in {self.timeout:g} seconds"
                    elif os.fstat(output.fileno()).st_size > MAX_OUTPUT:
                        problem = f"it has written more than {MAX_OUTPUT} bytes"
            process.kill()
            code = process.wait()
            texts: list[str] = []
            for file in (output, errors):
                file.seek(0)
                text = file.read(MAX_OUTPUT).decode(errors="backslashreplace")
                texts.append(text.replace("\r\n", "\n"))
        return Result(code, texts[0], texts[1], problem)


def load(build: Path, name: str) -> Toolchain:
    """Return one of the compilers, with the tools that CMake has found for a build folder."""
    path = build / "harness.json"
    if not path.exists():
        raise HarnessError(f"{path} does not exist: build the project first")
    tools: dict[str, str] = json.loads(path.read_text(encoding="utf-8"))

    def tool(which: str) -> str:
        if not tools[which]:
            raise HarnessError(f"{which} was not found when the project was configured")
        return tools[which]

    compiler = tool({THIS: "compiler", "cl": "cl"}.get(name, "clang"))
    linker: tuple[str, ...] = ()
    libraries: tuple[str, ...] = ()
    if tools["cl"] and name in {THIS, "cl"}:
        # There is another link.exe in the PATH, the one of Git, which links files.
        linker = (str(Path(tools["cl"]).with_name("link.exe")),)
        # In the headers of Microsoft, printf is not a function of the library but an inline
        # one. This file has it for the programs that declare it.
        libraries = ("libcmt.lib", "legacy_stdio_definitions.lib")
    elif tools["lld-link"] and tools["runtime"]:
        linker = (tools["lld-link"], "/nodefaultlib")
        names = ("start.obj", "msvcrt.lib", "kernel32.lib")
        libraries = tuple(str(Path(tools["runtime"], name)) for name in names)
    runner = () if os.name == "nt" else (tools["wine"],) if tools["wine"] else None
    return Toolchain(
        name,
        (compiler, *NAMES[name]),
        (*linker, "/nologo", "/subsystem:console") if linker else (),
        libraries,
        runner,
    )
