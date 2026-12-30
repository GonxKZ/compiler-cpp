#pragma once

#include <compiler/driver/CompilerOptions.h>

#include <string>
#include <vector>

namespace cpp20::compiler::driver {

struct CommandLine {
    CompilerOptions options;
    std::string error;  // what is wrong with the command, or nothing
};

// Reads the arguments of a command, without the name of the program. An argument like `@file`
// stands for the ones that are in the file.
CommandLine readCommandLine(const std::vector<std::string>& arguments);

}  // namespace cpp20::compiler::driver
