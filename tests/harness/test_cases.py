"""Tests of how the headers of the programs are read and written."""

from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

import cases
from cases import Diagnostic

PROGRAM = """\
// Dividing negative numbers truncates toward zero.
//
// rows: N1-06, N1-12
// options: -D LIMIT=10 -I include
// arguments: one "two words"
// exit: 3
// output:
//   -7 / 2 = -3
//
//     indented

// This comment is not part of the header.
int main() { return 3; }
"""


class FolderTest(unittest.TestCase):
    """Gives each test a folder where it writes the programs that it needs."""

    def setUp(self) -> None:
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)

    def write(self, name: str, text: str) -> None:
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(text.encode())

    def load(self, folder: str) -> list[cases.Case]:
        return cases.load(self.root / folder)

    def only(self, folder: str, header: str) -> cases.Case:
        """Return the case of a folder that has a single program with this header."""
        self.write(f"{folder}/sample.cpp", f"// What it is for.\n//\n{header}\nint main() {{}}\n")
        [case] = self.load(folder)
        return case


class ReadTest(FolderTest):
    def test_every_field_of_a_program(self) -> None:
        self.write("programs/division.cpp", PROGRAM)
        [case] = self.load("programs")
        self.assertEqual(case.name, "division")
        self.assertEqual(case.rows, ("N1-06", "N1-12"))
        include = str(self.root / "programs" / "include")
        self.assertEqual(case.options, ("-D", "LIMIT=10", "-I", include))
        self.assertEqual(case.arguments, ("one", "two words"))
        self.assertEqual(case.exit_code, 3)
        self.assertEqual(case.output, "-7 / 2 = -3\n\n  indented\n")

    def test_a_program_that_only_says_its_rows(self) -> None:
        case = self.only("programs", "// rows: N1-14")
        self.assertEqual((case.exit_code, case.output, case.arguments), (0, "", ()))

    def test_the_errors_of_an_incorrect_program(self) -> None:
        case = self.only(
            "errors",
            "// error: 5:12\n// error: 6:1 [E3001]\n// error: 7:2 [E3001] «y» no está declarado",
        )
        self.assertEqual(
            case.errors,
            (
                Diagnostic(5, 12),
                Diagnostic(6, 1, "E3001"),
                Diagnostic(7, 2, "E3001", "«y» no está declarado"),
            ),
        )

    def test_an_error_in_a_file_that_the_program_includes(self) -> None:
        case = self.only("errors", "// error: broken.h:2:5")
        self.assertEqual(case.errors, (Diagnostic(2, 5, file="broken.h"),))

    def test_what_a_program_uses_and_is_not_supported(self) -> None:
        case = self.only("unsupported", "// unsupported: 5 new y delete")
        self.assertEqual(case.unsupported, Diagnostic(5, None, None, "new y delete"))
        case = self.only("unsupported", "// unsupported: 5 [E2001] new y delete")
        self.assertEqual(case.unsupported, Diagnostic(5, None, "E2001", "new y delete"))

    def test_a_folder_is_one_program(self) -> None:
        self.write("programs/two_files/main.cpp", "// Two files.\n// rows: N2-02\n")
        self.write("programs/two_files/other.cpp", "int f() { return 1; }\n")
        self.write("programs/two_files/shared/other.h", "int f();\n")
        [case] = self.load("programs")
        self.assertEqual(case.name, "two_files")
        folder = self.root / "programs" / "two_files"
        self.assertEqual(case.sources, (folder / "main.cpp", folder / "other.cpp"))


class RejectTest(FolderTest):
    """A header with a mistake never passes for a program that asks for less."""

    def rejects(self, folder: str, header: str, message: str) -> None:
        with self.assertRaisesRegex(cases.HarnessError, message):
            self.only(folder, header)

    def test_a_field_that_does_not_exist(self) -> None:
        self.rejects("programs", "// rows: N1-01\n// exti: 3", r"sample\.cpp:4: .*exti: 3")
        self.rejects("programs", "// rows: N1-01\n// error: 5:1", "error: 5:1")

    def test_a_field_twice(self) -> None:
        self.rejects("programs", "// rows: N1-01\n// exit: 1\n// exit: 2", "exit")

    def test_what_every_program_needs(self) -> None:
        self.rejects("programs", "// exit: 3", "rows")
        self.rejects("errors", "// options: -D X", "error")
        self.rejects("unsupported", "// options: -D X", "unsupported")
        self.write("programs/sample.cpp", "// rows: N1-01\nint main() {}\n")
        with self.assertRaisesRegex(cases.HarnessError, "what it is for"):
            self.load("programs")

    def test_a_value_that_is_not_what_the_field_asks_for(self) -> None:
        for header in [
            "// rows: N1-1",
            "// rows: N1-01 N1-02",
            "// rows: N1-01\n// exit: 256",
            "// rows: N1-01\n// exit: -1",
            "// rows: N1-01\n// exit:",
            "// rows: N1-01\n// options: -O2",
            '// rows: N1-01\n// arguments: "one',
            "// rows: N1-01\n// output: text",
            "// rows: N1-01\n// output:\n// text",
        ]:
            with self.subTest(header):
                self.rejects("programs", header, "sample")
        for header in ["// error: 5", "// error: line 5", "// error: 5:1 E3001"]:
            with self.subTest(header):
                self.rejects("errors", header, "sample")
        for header in ["// unsupported: plantillas", "// unsupported: 5"]:
            with self.subTest(header):
                self.rejects("unsupported", header, "sample")

    def test_a_file_that_nobody_would_compile(self) -> None:
        self.write("programs/notes.cc", PROGRAM)
        with self.assertRaisesRegex(cases.HarnessError, "notes.cc"):
            self.load("programs")

    def test_a_folder_without_main(self) -> None:
        self.write("programs/two_files/other.cpp", PROGRAM)
        with self.assertRaisesRegex(cases.HarnessError, "main.cpp"):
            self.load("programs")

    def test_a_folder_without_programs(self) -> None:
        (self.root / "programs").mkdir()
        with self.assertRaisesRegex(cases.HarnessError, "programs"):
            self.load("programs")


class PendingTest(FolderTest):
    def pending(self, text: str) -> frozenset[str]:
        self.write("programs/one.cpp", PROGRAM)
        self.write("programs/two.cpp", PROGRAM)
        self.write("programs/pending.txt", text)
        return cases.pending(self.root / "programs", self.load("programs"))

    def test_the_names_of_the_list(self) -> None:
        self.assertEqual(self.pending("# A comment.\n\none\n"), {"one"})

    def test_a_program_that_does_not_exist(self) -> None:
        with self.assertRaisesRegex(cases.HarnessError, "three"):
            self.pending("one\nthree\n")

    def test_no_list(self) -> None:
        self.write("programs/one.cpp", PROGRAM)
        self.assertEqual(cases.pending(self.root / "programs", self.load("programs")), set())


class WriteTest(FolderTest):
    """What --update writes in the headers."""

    def test_the_output_and_the_exit_code(self) -> None:
        self.write("programs/division.cpp", PROGRAM)
        [case] = self.load("programs")
        cases.write_result(case, 4, "a\n\n  b\n")
        [case] = self.load("programs")
        self.assertEqual((case.exit_code, case.output), (4, "a\n\n  b\n"))
        text = (self.root / "programs/division.cpp").read_text(encoding="utf-8")
        self.assertIn('// arguments: one "two words"\n// exit: 4\n// output:\n//   a\n//\n', text)
        self.assertTrue(text.endswith(PROGRAM[PROGRAM.index("\n// This comment") :]))

    def test_a_program_that_writes_nothing_and_ends_with_zero(self) -> None:
        self.write("programs/division.cpp", PROGRAM)
        [case] = self.load("programs")
        cases.write_result(case, 0, "")
        text = (self.root / "programs/division.cpp").read_text(encoding="utf-8")
        self.assertNotIn("exit:", text)
        self.assertNotIn("output:", text)

    def test_an_output_that_a_header_cannot_have(self) -> None:
        self.write("programs/division.cpp", PROGRAM)
        [case] = self.load("programs")
        # Editors remove the spaces at the end of a line, and then the test would fail.
        for output in ("1 2 \n3\n", "1 2"):
            with (
                self.subTest(output),
                self.assertRaisesRegex(cases.HarnessError, r"division\.cpp.*line"),
            ):
                cases.write_result(case, 0, output)
        self.assertEqual((self.root / "programs/division.cpp").read_bytes(), PROGRAM.encode())

    def test_the_errors_keep_the_code_that_somebody_has_written(self) -> None:
        case = self.only("errors", "// error: 5:12 [E3001]\n// error: 5:20 [E3002]")
        cases.write_errors(case, [Diagnostic(5, 12), Diagnostic(5, 30)])
        [case] = self.load("errors")
        self.assertEqual(case.errors, (Diagnostic(5, 12, "E3001"), Diagnostic(5, 30)))

    def test_the_errors_move_with_the_program_when_the_header_grows(self) -> None:
        case = self.only("errors", "// error: 5:12 [E3001]")
        found = [Diagnostic(5, 12), Diagnostic(6, 1), Diagnostic(2, 5, file="other.h")]
        cases.write_errors(case, found)
        [case] = self.load("errors")
        moved = (Diagnostic(7, 12, "E3001"), Diagnostic(8, 1), Diagnostic(2, 5, file="other.h"))
        self.assertEqual(case.errors, moved)


if __name__ == "__main__":
    unittest.main()
