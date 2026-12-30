"""Tests of how the tools that CMake has found become compilers for the harness."""

from __future__ import annotations

import json
import os
import unittest
from pathlib import Path

import toolchains
from cases import HarnessError
from test_cases import FolderTest
from toolchains import THIS, Toolchain

TOOLS = {
    "compiler": "/build/cpp20-compiler",
    "clang": "/usr/bin/clang",
    "lld-link": "/usr/bin/lld-link",
    "cl": "",
    "wine": "/usr/bin/wine",
    "runtime": "/build/runtime",
}


class LoadTest(FolderTest):
    def load_with(self, name: str, **changes: str) -> Toolchain:
        """Return a compiler when CMake has found all the tools, with some changes."""
        tools = TOOLS | {key.replace("_", "-"): path for key, path in changes.items()}
        self.write("harness.json", json.dumps(tools))
        return toolchains.load(self.root, name)

    def test_without_visual_studio_all_link_with_the_runtime(self) -> None:
        for name, compiler in ((THIS, "/build/cpp20-compiler"), ("clang", "/usr/bin/clang")):
            found = self.load_with(name)
            self.assertEqual((found.compiler[0], found.linker[0]), (compiler, "/usr/bin/lld-link"))
            self.assertIn("/nodefaultlib", found.linker)
            start, *_ = map(Path, found.libraries)
            self.assertEqual(start, Path("/build/runtime/start.obj"))

    def test_with_visual_studio_only_clang_links_with_the_runtime(self) -> None:
        cl = str(self.root / "bin" / "cl.exe")
        for name in (THIS, "cl"):
            found = self.load_with(name, cl=cl)
            # Git for Windows brings another link.exe, which does something else.
            self.assertEqual(found.linker[0], str(self.root / "bin" / "link.exe"))
            self.assertIn("legacy_stdio_definitions.lib", found.libraries)
        self.assertEqual(self.load_with("clang", cl=cl).linker[0], "/usr/bin/lld-link")

    @unittest.skipIf(os.name == "nt", "Windows does not need Wine")
    def test_what_runs_the_programs(self) -> None:
        self.assertEqual(self.load_with("clang").runner, ("/usr/bin/wine",))
        self.assertIsNone(self.load_with("clang", wine="").runner)

    def test_undefined_behaviour_stops_the_programs(self) -> None:
        self.assertIn("-fsanitize=undefined", self.load_with("ubsan").compiler)
        self.assertNotIn("-fsanitize=undefined", self.load_with("clang").compiler)

    def test_a_compiler_that_is_not_there(self) -> None:
        for name, tool in (("clang", "clang"), ("ubsan", "clang"), ("cl", "cl")):
            with self.assertRaisesRegex(HarnessError, f"^{tool} was not found"):
                self.load_with(name, **{tool: ""})

    def test_a_linker_that_is_not_there(self) -> None:
        # To see that a program is rejected, nobody needs it.
        for missing in ("lld_link", "runtime"):
            found = self.load_with(THIS, **{missing: ""})
            with self.assertRaisesRegex(HarnessError, "lld-link"):
                found.link([], self.root / "program.exe")

    def test_a_project_that_nobody_has_configured(self) -> None:
        with self.assertRaisesRegex(HarnessError, "build the project first"):
            toolchains.load(self.root, "clang")


if __name__ == "__main__":
    unittest.main()
