"""A compiler and a linker for the tests of the harness.

    fake_compiler.py -c program.cpp -o program.obj <options>
    fake_compiler.py /c program.cpp /Foprogram.obj <options>
    fake_compiler.py /out:program.exe program.obj...

After its header, a program has Python. In place of an .exe, Python runs the objects one after
another, with the first one at the end, as if it called the rest. The lines that start with
"#compiler" or "#linker" run here instead, once the output is written, to do what a compiler
that is wrong would do.
"""

from __future__ import annotations

import sys
from pathlib import Path


def main() -> None:
    if sys.argv[1] in {"-c", "/c"}:
        role, inputs = "#compiler ", [Path(sys.argv[2])]
        output = Path(sys.argv[4] if sys.argv[3] == "-o" else sys.argv[3].removeprefix("/Fo"))
    else:
        role, inputs = "#linker ", [Path(name) for name in (*sys.argv[3:], sys.argv[2])]
        output = Path(sys.argv[1].removeprefix("/out:"))

    lines = [line for path in inputs for line in path.read_text(encoding="utf-8").splitlines()]
    code = "\n".join(line for line in lines if not line.startswith("//"))
    output.write_text(code + "\n", encoding="utf-8")
    for line in lines:
        if line.startswith(role):
            exec(line.removeprefix(role), {"sys": sys, "source": inputs[0], "output": output})


if __name__ == "__main__":
    main()
