#pragma once

#include <cstdint>

namespace cpp20::compiler::diagnostics {

// The number that an error shows between brackets. Each module lists its own in a header of
// its folder, and the thousands say which phase it is:
//
//   1000  lexer and preprocessor
//   2000  parser
//   3000  semantic analysis
//   8000  code generation and object file
//   9000  command line and linker
enum class DiagnosticCode : std::uint16_t {};

}  // namespace cpp20::compiler::diagnostics
