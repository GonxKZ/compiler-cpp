"""Check that the programs cover the tables of docs/alcance.md.

Each row needs a program in tests/programs, and each name of what stays out, one in
tests/unsupported, where there can also be programs for the names of what comes in level 2.
The rows of level 2 that a program needs also have to be in its header, because without them
it would seem that version 0.2.0 has to compile it.
"""

from __future__ import annotations

import re
import sys
from collections.abc import Collection
from pathlib import Path

import cases
from cases import Case, HarnessError

ROOT = Path(__file__).resolve().parent.parent.parent
ROW = re.compile(r"^\| (N\d-\d\d) \|", re.MULTILINE)
# The last cell has the names with which this compiler rejects something until its version.
LATER = re.compile(r"^\| N2-\d\d \|.*\|([^|]*)\|$", re.MULTILINE)
OUTSIDE = re.compile(r"^## Fuera.*?(?=^## )", re.MULTILINE | re.DOTALL)
NAME = re.compile(r"`([^`]+)`")
# What cannot be told by the text alone is not here: overloads and structures by value.
MARKS = {
    "N2-01": r"#\s*define\s+\w+\(",
    "N2-04": r"\bnamespace\b",
    "N2-05": r"\w\**&\s*\w|\bint ?\(&",
    "N2-06": r"\benum\b",
    "N2-07": r"\bswitch\b",
    "N2-08": r"\b(static_assert|constexpr|constinit)\b",
    "N2-09": r"\b(auto|typedef)\b|\busing\s+\w+\s*=",
    "N2-10": r"\bfor\s*\([^;:]*[^;:]:[^;:][^;]*\)",
    "N2-11": r"^[ \t]+static\b",
    "N2-12": r"\b(wchar_t|char(8|16|32)_t)\b|\b(L|u8|u|U)[\"']",
    "N2-13": r"\[\[",
    "N2-14": r"\b(float|double)\b|\d\.\d",
    "N2-15": r"\bstruct\b",
    "N2-17": r"\w\{|\{\s*\.\w|\w \w+ = \{|\(\{",
    "N2-18": r"\binline\b",
}
TEXTS_AND_COMMENTS = re.compile(
    r"""R"(?P<word>[^()\\\s]*)\(.*?\)(?P=word)" | "(?:\\.|[^"\\\n])*" | '(?:\\.|[^'\\\n])+'
    | //[^\n]* | /\*.*?\*/""",
    re.DOTALL | re.VERBOSE,
)


def level_two(case: Case) -> set[str]:
    """Return the rows of level 2 that can be seen in the code of a program."""
    alone = case.main.stem == case.name
    files = [case.main] if alone else [x for x in case.main.parent.rglob("*") if x.is_file()]
    found = {"N2-02"} if len(case.sources) > 1 else set[str]()
    for path in files:
        code = TEXTS_AND_COMMENTS.sub(
            lambda match: match[0][0] * 2 if match[0][0] in "\"'" else " ",
            path.read_text(encoding="utf-8"),
        )
        found |= {row for row, mark in MARKS.items() if re.search(mark, code, re.MULTILINE)}
    return found


def problems(document: str, programs: Collection[Case], unsupported: Collection[Case]) -> list[str]:
    """Compare the headers with the document and return what does not match."""
    rows = ROW.findall(document)
    outside = OUTSIDE.search(document)
    if not rows or not outside:
        raise HarnessError("The document does not have the tables with the rows and with the names")
    cells = [line.split("|")[1] for line in outside[0].splitlines() if line.startswith("| `")]
    names = [name for cell in cells for name in NAME.findall(cell)]
    later = [name for cell in LATER.findall(document) for name in NAME.findall(cell)]

    used = {row for case in programs for row in case.rows}
    found = [f"No program has the row {row}" for row in rows if row not in used]
    for case in programs:
        found += [f"{case.name}: there is no row {row}" for row in case.rows if row not in rows]
        seen = level_two(case)
        said = set(case.rows) & {"N2-02", *MARKS}
        found += [
            f"{case.name}: it uses {row}, and its header does not say so"
            for row in sorted(seen - said)
        ]
        found += [
            f"{case.name}: it says that it uses {row}, and it does not"
            for row in sorted(said - seen)
        ]

    rejected = {case.name: case.unsupported.text for case in unsupported if case.unsupported}
    found += [f"No program is about «{name}»" for name in names if name not in rejected.values()]
    found += [
        f"{case}: «{name}» is not a name of the tables"
        for case, name in rejected.items()
        if name not in names + later
    ]
    return found


def main() -> int:
    tests = ROOT / "tests"
    document = (ROOT / "docs" / "alcance.md").read_text(encoding="utf-8")
    try:
        programs, unsupported = (cases.load(tests / name) for name in ("programs", "unsupported"))
        found = problems(document, programs, unsupported)
    except HarnessError as error:
        sys.exit(str(error))
    for problem in found:
        print(problem)
    print(f"{len(programs) + len(unsupported)} programs and the tables: {len(found)} problems")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
