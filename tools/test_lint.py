"""Tests of which C++ files lint.py analyses. It runs them too, as one more check."""

from __future__ import annotations

import unittest

import lint


class AffectsEveryFileTest(unittest.TestCase):
    def test_what_says_how_to_build_or_to_analyse(self) -> None:
        for name in [
            ".clang-tidy",
            ".github/workflows/ci.yml",
            "CMakeLists.txt",
            "CMakePresets.json",
            "cmake/Warnings.cmake",
            "src/driver/CMakeLists.txt",
            "src/driver/Version.h.in",
            "tests/.clang-tidy",
            "tests/support/CMakeLists.txt",
            "tools/lint.py",
            "tools/uv.lock",
        ]:
            with self.subTest(name):
                self.assertTrue(lint.affects_every_file(name))

    def test_nothing_else(self) -> None:
        for name in [
            ".github/workflows/release.yml",
            "README.md",
            "include/compiler/ir/IR.h",
            "src/ir/IR.cpp",
            "tests/abi/planted_errors.json",
            "tools/planted_errors.py",
        ]:
            with self.subTest(name):
                self.assertFalse(lint.affects_every_file(name))


class NotCompiledTest(unittest.TestCase):
    def test_names_the_sources_that_this_configuration_leaves_out(self) -> None:
        compiled = lint.Compilation(
            directory=str(lint.BUILD), command="", file=str(lint.ROOT / "src/ir/IR.cpp")
        )
        registered = ["src/ir/IR.cpp", "include/compiler/ir/IR.h", "tests/lexer/fuzz_lexer.cpp"]
        self.assertEqual(lint.not_compiled(registered, [compiled]), ["tests/lexer/fuzz_lexer.cpp"])


if __name__ == "__main__":
    unittest.main()
