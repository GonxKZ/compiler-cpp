#pragma once

#include <compiler/common/diagnostics/Diagnostic.h>

namespace cpp20::compiler::driver {

inline constexpr diagnostics::DiagnosticCode CANNOT_READ_INPUT{9001};
inline constexpr diagnostics::DiagnosticCode BAD_COMMAND{9002};
inline constexpr diagnostics::DiagnosticCode MISSING_PHASE{9003};
inline constexpr diagnostics::DiagnosticCode CANNOT_WRITE_OUTPUT{9004};
inline constexpr diagnostics::DiagnosticCode OPTION_WITHOUT_EFFECT{9005};
inline constexpr diagnostics::DiagnosticCode INTERNAL_ERROR{9006};

}  // namespace cpp20::compiler::driver
