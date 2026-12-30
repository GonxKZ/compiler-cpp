"""Tests of the programs that are written at random and of how two compilers are compared."""

from __future__ import annotations

import contextlib
import hashlib
import io
import os
import re
import subprocess
import sys
import unittest
from pathlib import Path

import random_programs
from random_programs import Variable
from ranges import INT, TYPES
from test_cases import FolderTest
from test_run import FAKE
from toolchains import Toolchain

FOLDER = Path(__file__).parent
TEXTS = re.compile(r""""[^"]*"|'(\\?.)'""")


class WriteTest(unittest.TestCase):
    def test_a_seed_always_gives_the_same_program(self) -> None:
        # Between two versions of Python, only random() is sure to give the same numbers, and the
        # order of a set changes from one process to the next. When the generator changes on
        # purpose, so does this number.
        programs = "\n".join(map(random_programs.write, range(1, 21)))
        digest = hashlib.sha256(programs.encode()).hexdigest()
        self.assertEqual(digest[:16], "6bc5ae678b3d9862")
        for order in ("1", "2"):
            code = "import random_programs as r; print(*map(r.write, range(1, 21)), sep='\\n')"
            result = subprocess.run(
                [sys.executable, "-X", "utf8", "-c", code],
                cwd=FOLDER,
                env={**os.environ, "PYTHONHASHSEED": order},
                capture_output=True,
                text=True,
                check=True,
            )
            self.assertEqual(result.stdout, f"{programs}\n")

    def test_another_seed_gives_another_program(self) -> None:
        self.assertEqual(len(set(map(random_programs.write, range(50)))), 50)

    def test_every_part_of_the_language_is_used(self) -> None:
        programs = [TEXTS.sub(" ", random_programs.write(seed)) for seed in range(1, 101)]
        parts = [
            *(f"{kind.name} " for kind in TYPES),
            *("if (", "else {", "for (", "while (", "do {", "break;", "continue;", "return "),
            *(" + ", " - ", " * ", " / ", " % ", " & ", " | ", " ^ ", " << ", " >> "),
            *(" += ", " -= ", " *= ", " /= ", " %= ", " &= ", " |= ", " ^= ", " <<= ", " >>= "),
            *(" == ", " != ", " < ", " <= ", " > ", " >= ", " && ", " || ", " ? "),
            *("!", "~", " -", "++", "--", "static_cast<", "sizeof(", "const ", "static "),
            *("* p", "&v", "][", "] = {", "#define ", "0x", "0b", "ULL"),
        ]
        rare = {
            part: count
            for part in parts
            if (count := sum(part in program for program in programs)) < len(programs) // 10
        }
        self.assertEqual(rare, {})

    def test_a_constant_that_could_be_zero_never_divides(self) -> None:
        # cl.exe rejects it, although the program checks before that it is not zero.
        writer = random_programs.Writer(1)
        writer.scopes[0].append(Variable("constant", INT, INT.values, is_constant=True))
        for _ in range(100):
            self.assertNotRegex(writer.guarded_division(1).text, "[/%] constant")

    def test_a_global_variable_never_has_a_comma(self) -> None:
        # With seed 127, cl.exe had an internal error in the first value of one.
        writer = random_programs.Writer(1)
        for _ in range(100):
            self.assertNotIn(",", writer.comma(0).text)


class CheckTest(FolderTest):
    """Compares two compilers that only differ in the options with which Python runs."""

    def check(self, code: str, *options: str) -> tuple[bool, str]:
        compilers = [
            Toolchain("one", FAKE, FAKE, runner=(sys.executable,)),
            Toolchain("other", FAKE, FAKE, runner=(sys.executable, *options)),
        ]
        written = io.StringIO()
        with contextlib.redirect_stdout(written):
            passed = random_programs.check(
                range(7, 9), compilers, self.root, lambda seed: f"seed = {seed}\n{code}\n"
            )
        return passed, written.getvalue()

    def test_two_that_agree(self) -> None:
        passed, written = self.check('print(seed, "end", sep="\\n")')
        self.assertTrue(passed, written)
        self.assertIn("random programs with one and other: 2 right, 0 wrong", written)

    def test_two_that_write_something_different(self) -> None:
        passed, written = self.check('print(__debug__ or seed > 7, "end", sep="\\n")', "-O")
        self.assertFalse(passed)
        # Whoever reads this has to be able to repeat it.
        found = "seed 7: one and other do not write the same"
        for text in (found, "-True", "+False", "1 right, 1 wrong", "\nseed = 7\n"):
            self.assertIn(text, written)
        self.assertNotIn("seed 8", written)

    def test_what_does_not_go_to_the_output(self) -> None:
        passed, written = self.check(
            'import sys; print(__debug__, file=sys.stderr); print("end")', "-O"
        )
        self.assertTrue(passed, written)

    def test_two_that_end_with_different_codes(self) -> None:
        passed, written = self.check('print("end"); raise SystemExit(__debug__ + 1)', "-O")
        self.assertFalse(passed)
        self.assertIn("seed 7: one ends with 2, and other, with 1", written)

    def test_a_program_that_breaks_with_both(self) -> None:
        passed, written = self.check("print(1)")
        self.assertFalse(passed)
        self.assertIn("seed 7: with one, it breaks and ends with 0", written)

    def test_a_program_that_does_not_compile(self) -> None:
        passed, written = self.check('#compiler output.unlink(); sys.exit("it is wrong")')
        self.assertFalse(passed)
        self.assertIn("seed 7: with one, it does not compile", written)
        self.assertIn("it is wrong", written)


if __name__ == "__main__":
    unittest.main()
