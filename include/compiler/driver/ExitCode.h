#pragma once

namespace cpp20::compiler::driver {

// What the compiler ends with. Unless it is Success, it has not touched the output file.
enum class ExitCode {
    Success = 0,
    InvalidInput = 1,    // the program is wrong, or it cannot be read
    InvalidCommand = 2,  // the command is badly written
    CannotFinish = 3,    // a phase is missing, the output cannot be written or it has a bug
};

}  // namespace cpp20::compiler::driver
