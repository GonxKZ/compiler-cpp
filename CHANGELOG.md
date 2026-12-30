# Changelog

What changes for whoever uses the program or builds it. The format is that of [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the versions follow [Semantic Versioning](https://semver.org/).

## [Unreleased]

Nothing has been published yet. This is what has changed since the code of 2025.

### Added

- `-c` compiles the first program. A function without parameters that returns an integer, such as `int main() { return 42; }`, becomes an object that `link.exe` and `lld-link` accept. Anything else is an error that names what is not supported yet.
- `-fsyntax-only` only checks the program. `--emit-ast` and `--emit-ir` write its tree and its intermediate representation.
- An error shows the file, the line, the column, a code, and the line of the program with a mark under the place. In a terminal it has colors, unless the variable `NO_COLOR` exists. After 20 errors, the rest are only counted.
- `cmake --workflow --preset dev` configures, builds and tests the project from a clean clone, on Linux and on Windows. The preset `release` builds what is installed, and `asan` finds errors with sanitizers.
- The program ends with 1 if the input has errors or cannot be read, 2 if the command is wrong and 3 if it needs something that the compiler cannot do yet, and it says which. If it does not end with 0, it does not create the output or change the one that was there.
- `docs/arquitectura.md` explains the phases and what each one gives to the next.

### Changed

- The README says what works today, and `docs/alcance.md` what each version will accept.
- `-O0`, `-O1`, `-O2`, `-O3`, `-Os` and `-g` give a warning, because they change nothing.
- The calling convention follows the rules of Windows x64 for structures, vectors, arguments on the stack and the size of the frame.
- A command reads at most 200 response files (`@file`), counting the ones that others name.
- The tests use GoogleTest 1.18.0 if it is not installed in the system.

### Removed

- LLVM is no longer needed to build the project. No file used it.
- The options of CMake for the examples, LTO, precompiled headers, LLVM, modules and coroutines.
- `-v`, which named each file that it loaded, and `-V`, which was another name of `--version`.
- The options that did nothing: `-w`, `-W…`, `-pedantic`, `-L`, `-l`, `-g2`, `-ggdb` and the standards before C++20. Now they are an error.
- The parser, the semantic analysis, the tree and the symbols of 2025, which the new phases replace. `git show archive/pre-cleanup:src/frontend/Parser.cpp` prints one of their files, and `docs/alcance.md` has the whole list.

### Fixed

- The program no longer ends with 0 after reading a file that it has not compiled.
- The text of a source file was lost when it was loaded.
- `/?` shows the help.
