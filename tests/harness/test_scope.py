"""Tests of the comparison between the programs and docs/alcance.md."""

from __future__ import annotations

import unittest

import scope
from cases import Case
from test_cases import FolderTest

DOCUMENT = """\
# Qué admite

| Id | Admite |
|---|---|
| N1-01 | `int` |
| N1-02 | punteros |

| Id | Admite | Hasta entonces se rechaza como |
|---|---|---|
| N2-06 | `enum` y `enum class` | `enumeraciones` |

## Fuera, con un error que lo dice

| Nombre | Qué abarca |
|---|---|
| `plantillas` | `template` y lo que lleva dentro |
| `uniones`, `campos de bits` | lo que dicen |

## Código retirado

| Piezas | Por qué salen |
|---|---|
| `modules/` | escribe siempre lo mismo |
"""


class ScopeTest(FolderTest):
    """Starts from programs that cover the whole document."""

    def setUp(self) -> None:
        super().setUp()
        self.program("one", "N1-01")
        self.program("two", "N1-01, N1-02")
        self.program("three", "N2-06", "enum Color { RED };")
        for name in ("plantillas", "uniones", "campos de bits"):
            self.write(f"unsupported/{name}.cpp", f"// It is out.\n// unsupported: 3 {name}\n")

    def program(self, name: str, rows: str, code: str = "") -> None:
        self.write(f"programs/{name}.cpp", f"// It is for something.\n// rows: {rows}\n\n{code}\n")

    def problems(self) -> list[str]:
        return scope.problems(DOCUMENT, self.load("programs"), self.load("unsupported"))

    def test_when_all_is_covered(self) -> None:
        self.assertEqual(self.problems(), [])

    def test_a_row_without_programs(self) -> None:
        (self.root / "programs/one.cpp").unlink()
        self.assertEqual(self.problems(), [])
        (self.root / "programs/two.cpp").unlink()
        self.assertEqual(
            self.problems(), ["No program has the row N1-01", "No program has the row N1-02"]
        )

    def test_a_row_that_does_not_exist(self) -> None:
        self.program("one", "N1-03")
        self.assertEqual(self.problems(), ["one: there is no row N1-03"])

    def test_a_name_without_programs(self) -> None:
        (self.root / "unsupported/campos de bits.cpp").unlink()
        self.assertEqual(self.problems(), ["No program is about «campos de bits»"])

    def test_a_name_that_is_not_out(self) -> None:
        self.write("unsupported/other.cpp", "// It is out.\n// unsupported: 3 modules/\n")
        self.assertEqual(self.problems(), ["other: «modules/» is not a name of the tables"])

    def test_a_name_of_level_two(self) -> None:
        self.write("unsupported/other.cpp", "// It comes later.\n// unsupported: 3 enumeraciones\n")
        self.assertEqual(self.problems(), [])
        self.write("unsupported/other.cpp", "// It comes later.\n// unsupported: 3 enum class\n")
        self.assertEqual(self.problems(), ["other: «enum class» is not a name of the tables"])

    def test_what_a_program_uses_and_does_not_say(self) -> None:
        self.program("one", "N1-01", "enum Color { RED };")
        self.assertEqual(self.problems(), ["one: it uses N2-06, and its header does not say so"])

    def test_what_a_program_says_and_does_not_use(self) -> None:
        self.program("one", "N1-01, N2-06", '// enum\nconst char* text = "enum";')
        self.assertEqual(self.problems(), ["one: it says that it uses N2-06, and it does not"])

    def test_every_file_of_a_program_counts(self) -> None:
        self.write("programs/four/main.cpp", "// It is for something.\n// rows: N1-01\n")
        self.write("programs/four/inside/header.h", "enum Color { RED };\n")
        self.assertEqual(self.problems(), ["four: it uses N2-06, and its header does not say so"])

    def test_the_document_has_to_have_the_tables(self) -> None:
        no_cases: list[Case] = []
        for text in ("", DOCUMENT[: DOCUMENT.index("## Fuera")]):
            with self.assertRaisesRegex(scope.HarnessError, "table"):
                scope.problems(text, no_cases, no_cases)


if __name__ == "__main__":
    unittest.main()
