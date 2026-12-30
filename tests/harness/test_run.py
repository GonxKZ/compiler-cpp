"""Tests of what the harness says about a compiler, with one that does what each test asks for."""

from __future__ import annotations

import contextlib
import io
import sys
from dataclasses import replace
from pathlib import Path

import cases
import run
from run import MismatchError
from test_cases import FolderTest
from toolchains import THIS, Toolchain

# As this compiler, it writes in UTF-8 also on Windows.
FAKE = (sys.executable, "-X", "utf8", str(Path(__file__).with_name("fake_compiler.py")))
HEADER = "// It greets.\n// rows: N1-14\n// exit: 3\n// output:\n//   hello\n"
HELLO = f'{HEADER}print("hello"); sys.exit(3)\n'
IMPORTS = "import sys\n"


class HarnessTest(FolderTest):
    """Runs the harness, with the fake compiler, on the programs that a test writes."""

    compiler = THIS
    runner: tuple[str, ...] | None = (sys.executable,)

    def toolchain(self) -> Toolchain:
        return Toolchain(self.compiler, FAKE, FAKE, runner=self.runner)

    def harness(self, folder: str, *names: str, update: bool = False) -> tuple[bool, str]:
        """Return whether everything is as it should be and what the harness writes."""
        work = self.root / "work"
        written = io.StringIO()
        with contextlib.redirect_stdout(written):
            passed = run.check(self.root / folder, self.toolchain(), work, names, update=update)
        return passed, written.getvalue()

    def passes(self, folder: str, *names: str) -> str:
        passed, written = self.harness(folder, *names)
        self.assertTrue(passed, written)
        return written

    def fails(self, folder: str, *expected: str) -> str:
        """Check that the harness fails and that what it writes has these texts, in order."""
        passed, written = self.harness(folder)
        self.assertFalse(passed, written)
        position = 0
        for text in expected:
            position = written.find(text, position)
            self.assertNotEqual(position, -1, f"{text!r} is not in:\n{written}")
        return written


class ProgramTest(HarnessTest):
    def program(self, code: str) -> None:
        """Write a program that has to write "hello" and end with 3, but does something else."""
        self.write("programs/sample.cpp", f"{HEADER}{IMPORTS}{code}\n")

    def test_one_that_is_right(self) -> None:
        self.program('print("hello"); sys.exit(3)')
        self.assertIn("1 right", self.passes("programs"))

    def test_one_that_does_not_compile(self) -> None:
        self.program('#compiler output.unlink(); sys.exit("sample.cpp:8:1: error: no")')
        self.fails("programs", "sample: it does not compile", "error: no", "1 wrong")

    def test_an_error_that_comes_after_many_warnings(self) -> None:
        said = '"warning: something\\n" * 100 + "sample.cpp:8:1: error: no"'
        self.program(f"#compiler output.unlink(); sys.exit({said})")
        written = self.fails("programs", "sample: it does not compile", "error: no")
        self.assertNotIn("warning", written)

    def test_a_compiler_that_leaves_a_file_after_an_error(self) -> None:
        self.program("#compiler sys.exit(1)")
        self.fails("programs", "sample: it does not compile", "leaves sample.obj")

    def test_a_compiler_that_writes_no_file_and_does_not_say_so(self) -> None:
        self.program("#compiler output.unlink()")
        self.fails("programs", "sample: there is no sample.obj")

    def test_a_compiler_that_does_not_end(self) -> None:
        said = 'print("sample.cpp:8:1: error: no", flush=True)'
        self.program(f"#compiler {said}\n#compiler while True: pass")
        [case] = self.load("programs")
        with self.assertRaisesRegex(MismatchError, "it does not compile") as raised:
            run.build(case, replace(self.toolchain(), timeout=0.5), self.root)
        self.assertIn("it has not ended in 0.5 seconds", raised.exception.details)

    def test_one_that_does_not_link(self) -> None:
        self.program('#linker output.unlink(); sys.exit("undefined symbol: f")')
        self.fails("programs", "sample: it does not link", "undefined symbol: f")

    def test_another_output(self) -> None:
        self.program('print("bye"); sys.exit(3)')
        self.fails("programs", "sample: another output", "-hello", "+bye")

    def test_an_output_without_its_last_line_feed(self) -> None:
        self.program('print("hello", end=""); sys.exit(3)')
        self.fails("programs", "sample: another output", "-hello", "+hello (without a line feed)")

    def test_an_output_with_the_line_ends_of_windows(self) -> None:
        self.program(r'sys.stdout.buffer.write(b"hello\r\n"); sys.exit(3)')
        self.passes("programs")

    def test_another_exit_code(self) -> None:
        self.program('print("hello"); sys.exit(4)')
        self.fails("programs", "sample: it ends with 4 instead of 3")

    def test_one_that_does_not_end(self) -> None:
        self.program('print("hello")\nwhile True: pass')
        [case] = self.load("programs")
        program = run.build(case, self.toolchain(), self.root)
        with self.assertRaisesRegex(MismatchError, "it has not ended in 0.5 seconds"):
            run.execute(case, program, replace(self.toolchain(), timeout=0.5))

    def test_one_that_does_not_stop_writing(self) -> None:
        self.program('while True: print("hello" * 1000)')
        self.fails("programs", "sample: it has written more than")

    def test_the_arguments_and_the_options(self) -> None:
        self.write(
            "programs/sample.cpp",
            "// It writes what it gets.\n// rows: N1-14\n// options: -D A=1 -I include\n"
            '// arguments: one "two words"\n// output:\n//   one\n//   two words\n'
            '#compiler assert sys.argv[5:] == ["-D", "A=1", "-I", str(source.parent / "include")]\n'
            'import sys\nprint(*sys.argv[1:], sep="\\n")\n',
        )
        self.passes("programs")

    def test_a_program_with_several_files(self) -> None:
        self.write("programs/two/main.cpp", f"{HEADER}{IMPORTS}greet(); sys.exit(3)\n")
        self.write("programs/two/greet.cpp", 'def greet(): print("hello")\n')
        self.passes("programs")

    def test_a_path_with_spaces_and_accents(self) -> None:
        self.root = self.root / "año nuevo"
        self.program('print("hello"); sys.exit(3)')
        self.passes("programs")

    def test_a_computer_that_cannot_run_them(self) -> None:
        self.runner = None
        self.program("sys.exit(4)")
        self.assertIn("have not been run", self.passes("programs"))
        self.program('#linker output.unlink(); sys.exit("undefined symbol: f")')
        self.fails("programs", "sample: it does not link")

    def test_only_some_of_them(self) -> None:
        self.program("sys.exit(4)")
        self.write("programs/other.cpp", HEADER + IMPORTS + 'print("hello"); sys.exit(3)\n')
        self.assertIn("1 right", self.passes("programs", "other"))
        with self.assertRaisesRegex(cases.HarnessError, "third"):
            self.harness("programs", "other", "third")


class ErrorTest(HarnessTest):
    """An incorrect program, with the errors that the compiler has to give and the ones it gives."""

    def rejected(self, expected: list[str], given: list[str], code: int = 1) -> None:
        errors = "".join(f"{{source.parent}}/{line}\\n" for line in given)
        self.write(
            "errors/sample.cpp",
            "// It uses y without declaring it.\n"
            + "".join(f"// error: {line}\n" for line in expected)
            + f'#compiler output.unlink(); sys.stderr.write(f"{errors}"); sys.exit({code})\n',
        )

    def test_the_errors_that_it_expects(self) -> None:
        self.rejected(
            ["5:12", "7:3 [E3001]", "9:1 [E3002] «z» no está declarado"],
            [
                "sample.cpp:5:12: error: «y» no está declarado [E3001]",
                "sample.cpp:5:12: nota: está aquí",
                "sample.cpp:6:1: aviso: no se usa [E3009]",
                "sample.cpp:7:3: error: «y» no está declarado [E3001]",
                "sample.cpp:9:1: error: «z» no está declarado [E3002]",
            ],
        )
        self.passes("errors")

    def test_another_place(self) -> None:
        self.rejected(["5:12"], ["sample.cpp:5:11: error: no"])
        self.fails("errors", "sample: other errors", "-5:12", "+5:11 no")

    def test_another_code_or_another_text(self) -> None:
        self.rejected(["5:12 [E3001]"], ["sample.cpp:5:12: error: no [E3002]"])
        self.fails("errors", "sample: other errors", "-5:12 [E3001]", "+5:12 [E3002] no")
        self.rejected(["5:12 [E3001] sí"], ["sample.cpp:5:12: error: no [E3001]"])
        self.fails("errors", "sample: other errors", "-5:12 [E3001] sí", "+5:12 [E3001] no")

    def test_one_more_and_one_less(self) -> None:
        both = ["sample.cpp:5:12: error: no", "sample.cpp:6:1: error: no"]
        self.rejected(["5:12"], both)
        self.fails("errors", "sample: other errors", "+6:1 no")
        self.rejected(["5:12", "6:1"], both[:1])
        self.fails("errors", "sample: other errors", "-6:1")

    def test_two_errors_in_the_same_place(self) -> None:
        twice = ["sample.cpp:5:12: error: no", "sample.cpp:5:12: error: not that either"]
        self.rejected(["5:12"], twice)
        self.fails("errors", "sample: other errors", "+5:12 not that either")
        # Clang often says a second thing about the same mistake.
        self.compiler = "clang"
        self.passes("errors")

    def test_something_that_is_not_supported_is_not_the_mistake(self) -> None:
        # In the same place as the mistake, it would make the program seem right.
        text = "característica no admitida: variables"
        self.rejected(["5:12"], [f"sample.cpp:5:12: error: {text} [E2002]"])
        self.fails("errors", "sample: other errors", "-5:12", f"+5:12 [E2002] {text}")

    def test_an_error_in_a_file_that_the_program_includes(self) -> None:
        self.rejected(["broken.h:2:5"], ["include/broken.h:2:5: error: no"])
        self.passes("errors")
        self.rejected(["2:5"], ["include/broken.h:2:5: error: no"])
        self.fails("errors", "sample: other errors", "-2:5", "+broken.h:2:5 no")

    def test_one_that_compiles(self) -> None:
        self.write("errors/sample.cpp", "// It is wrong.\n// error: 5:12\n")
        self.fails("errors", "sample: it compiles")

    def test_a_compiler_that_breaks_instead_of_rejecting(self) -> None:
        self.rejected(["5:12"], ["sample.cpp:5:12: error: no"], code=3)
        self.fails("errors", "sample: the compiler ends with 3 instead of 1")

    def test_a_compiler_that_leaves_a_file_after_an_error(self) -> None:
        self.write("errors/sample.cpp", "// It is wrong.\n// error: 5:12\n#compiler sys.exit(1)\n")
        self.fails("errors", "sample", "leaves sample.obj")

    def test_msvc_only_has_to_reject_them(self) -> None:
        self.compiler = "cl"
        self.rejected(["5:12"], [r"sample.cpp(4): error C2065: no"], code=2)
        self.passes("errors")
        self.rejected(["5:12"], [], code=1)
        self.fails("errors", "sample: the compiler ends with 1 instead of 2")


class UnsupportedTest(HarnessTest):
    """A correct program with something that this compiler does not support."""

    def rejected(self, *given: str) -> None:
        errors = "".join(f"{{source}}:{line}\\n" for line in given)
        self.write(
            "unsupported/sample.cpp",
            "// It has a template.\n// unsupported: 5 [E2001] plantillas\n"
            f'#compiler output.unlink(); sys.stderr.write(f"{errors}"); sys.exit(1)\n',
        )

    def test_the_name_and_the_line_that_it_expects(self) -> None:
        self.rejected(
            "4:1: error: característica no admitida: conceptos [E2002]",
            "5:1: error: característica no admitida: plantillas [E2001]",
        )
        self.passes("unsupported")

    def test_another_name_another_line_or_another_code(self) -> None:
        for given in (
            "5:1: error: característica no admitida: conceptos [E2001]",
            "6:1: error: característica no admitida: plantillas [E2001]",
            "5:1: error: característica no admitida: plantillas [E2002]",
            "5:1: error: plantillas [E2001]",
            "5:1: aviso: característica no admitida: plantillas [E2001]",
        ):
            with self.subTest(given):
                self.rejected(given)
                self.fails("unsupported", "sample: other errors", "-5 [E2001]", "plantillas")

    def test_one_that_compiles(self) -> None:
        self.write("unsupported/sample.cpp", "// It is right.\n// unsupported: 5 plantillas\n")
        self.fails("unsupported", "sample: it compiles")

    def test_clang_has_to_accept_it(self) -> None:
        self.compiler = "clang"
        self.write("unsupported/sample.cpp", "// It is right.\n// unsupported: 5 plantillas\n")
        self.passes("unsupported")
        self.rejected("5:1: error: no")
        self.fails("unsupported", "sample: it does not compile", "error: no")


class PendingTest(HarnessTest):
    """The list of the programs that this compiler does not get right yet."""

    def setUp(self) -> None:
        super().setUp()
        self.write("programs/right.cpp", HEADER + IMPORTS + 'print("hello"); sys.exit(3)\n')
        self.write("programs/wrong.cpp", HEADER + IMPORTS + "sys.exit(4)\n")

    def test_one_in_the_list_that_fails(self) -> None:
        self.write("programs/pending.txt", "wrong\n")
        written = self.passes("programs")
        self.assertIn("1 right, 0 wrong, 1 pending", written)
        self.assertNotIn("warning", written)

    def test_one_in_the_list_that_is_already_right(self) -> None:
        self.write("programs/pending.txt", "right\nwrong\n")
        written = self.passes("programs")
        self.assertIn("warning: right is already right", written)
        self.assertNotIn("warning: wrong", written)

    def test_one_that_fails_and_is_not_in_the_list(self) -> None:
        self.write("programs/third.cpp", HEADER + IMPORTS + "sys.exit(4)\n")
        self.write("programs/pending.txt", "third\n")
        self.fails("programs", "wrong: another output", "1 right, 1 wrong, 1 pending")

    def test_nothing_is_known_of_what_does_not_run(self) -> None:
        self.runner = None
        self.write("programs/pending.txt", "right\nwrong\n")
        self.assertNotIn("warning", self.passes("programs"))

    def test_when_all_are_in_the_list_the_test_is_skipped(self) -> None:
        (self.root / "programs/right.cpp").unlink()
        self.write("programs/pending.txt", "wrong\n")
        self.assertRegex(self.passes("programs"), r"\ASkipped: ")

    def test_the_list_is_only_for_this_compiler(self) -> None:
        self.compiler = "clang"
        self.write("programs/pending.txt", "wrong\n")
        self.fails("programs", "wrong: another output", "1 right, 1 wrong")


class UpdateTest(HarnessTest):
    """What a compiler that is right does is written in the headers."""

    compiler = "clang"

    def test_the_output_and_the_exit_code(self) -> None:
        self.write("programs/sample.cpp", HEADER + IMPORTS + 'print("bye"); sys.exit(4)\n')
        passed, _ = self.harness("programs", update=True)
        self.assertTrue(passed)
        [case] = self.load("programs")
        self.assertEqual((case.exit_code, case.output), (4, "bye\n"))

    def test_the_place_of_the_errors(self) -> None:
        self.write(
            "errors/sample.cpp",
            "// It is wrong.\n// error: 1:1\n#compiler output.unlink(); "
            'sys.exit(f"{source}:3:12: error: no\\n{source.parent}/other.h:2:1: error: no")\n',
        )
        passed, _ = self.harness("errors", update=True)
        self.assertTrue(passed)
        [case] = self.load("errors")
        # Now the header has one line more, and what was in the third one is in the fourth.
        self.assertEqual([str(error) for error in case.errors], ["4:12", "other.h:2:1"])

    def test_a_program_that_does_not_compile(self) -> None:
        self.write("programs/sample.cpp", f"{HEADER}#compiler output.unlink(); sys.exit(1)\n")
        passed, written = self.harness("programs", update=True)
        self.assertFalse(passed)
        self.assertIn("sample: it does not compile", written)
        self.assertIn(HEADER, (self.root / "programs/sample.cpp").read_text(encoding="utf-8"))

    def test_only_what_clang_does_is_right(self) -> None:
        self.write("programs/sample.cpp", HELLO)
        for compiler, runner in ((THIS, (sys.executable,)), ("clang", None)):
            self.compiler, self.runner = compiler, runner
            with self.subTest(compiler), self.assertRaisesRegex(cases.HarnessError, "Clang"):
                self.harness("programs", update=True)


if __name__ == "__main__":
    import unittest

    unittest.main()
