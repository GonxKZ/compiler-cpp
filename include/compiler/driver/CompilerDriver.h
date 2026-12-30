#pragma once

namespace cpp20::compiler::driver {

// Runs the command `argv` from start to end and returns one of the values of ExitCode, also if
// there is an error in the compiler itself.
int run(int argc, const char* const* argv) noexcept;

}  // namespace cpp20::compiler::driver
