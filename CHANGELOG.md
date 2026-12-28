# Changelog

What changes for whoever uses the program or builds it. The format is that of [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the versions follow [Semantic Versioning](https://semver.org/).

## [Unreleased]

Nothing has been published yet. This is what has changed since the code of 2025.

### Added

- `cmake --workflow --preset dev` configures, builds and tests the project from a clean clone, on Linux and on Windows. The preset `release` builds what is installed, and `asan` finds errors with sanitizers.
- The program ends with 1 if an input file cannot be read, 2 if the command is wrong and 3 if it needs something that the compiler cannot do yet, and it says which.

### Changed

- The README and [docs/alcance.md](docs/alcance.md) say what works today and what each version will accept.
- The calling convention follows the rules of Windows x64 for structures, vectors, arguments on the stack and the size of the frame.
- A command reads at most 200 response files (`@file`), counting the ones that others name.
- The tests use GoogleTest 1.18.0 if it is not installed in the system.

### Removed

- LLVM is no longer needed to build the project. No file used it.
- The options of CMake for the examples, LTO, precompiled headers, LLVM, modules and coroutines.

### Fixed

- The program no longer ends with 0 after reading a file that it has not compiled.
- The text of a source file was lost when it was loaded.
