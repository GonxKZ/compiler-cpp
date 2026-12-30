"""Check, on Windows, that its DLLs have the functions that the lists of runtime/ name.

lld-link believes the lists. With a name that does not exist, a program would link and then
Windows would refuse to start it.
"""

from __future__ import annotations

import ctypes
import re
import sys
from pathlib import Path

LISTS = Path(__file__).resolve().parent.parent.parent / "runtime"


def main() -> int:
    wrong: list[str] = []
    for path in sorted(LISTS.glob("*.def")):
        _, _, functions = path.read_text(encoding="utf-8").partition("\nEXPORTS\n")
        names = re.findall(r"^ +(\w+)$", functions, re.MULTILINE)
        library = ctypes.CDLL(f"{path.stem}.dll")
        missing = [name for name in names if not hasattr(library, name)]
        print(f"{path.stem}.dll: {len(names) - len(missing)} of {len(names)} functions")
        wrong += missing if names else [path.name]
    print(*wrong, sep="\n")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
