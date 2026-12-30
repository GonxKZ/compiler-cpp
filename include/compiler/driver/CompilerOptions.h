#pragma once

#include <compiler/frontend/preprocessor/PreprocessorOptions.h>

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace cpp20::compiler::driver {

// What the command asks for.
enum class Action : std::uint8_t {
    Link,         // no option: a program
    Compile,      // -c
    CheckSyntax,  // -fsyntax-only
    Preprocess,   // -E
    EmitTree,     // --emit-ast
    EmitIR,       // --emit-ir
    ShowHelp,     // --help
    ShowVersion,  // --version
};

struct CompilerOptions {
    Action action = Action::Link;
    std::string input;
    // Empty without -o, but in -c, which has a name for the object: the one of the input.
    std::filesystem::path output;
    frontend::PreprocessorOptions preprocessor;
    // The ones that are taken so that other tools can call this one, and change nothing.
    std::vector<std::string> withoutEffect;
};

}  // namespace cpp20::compiler::driver
