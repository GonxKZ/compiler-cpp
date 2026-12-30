#pragma once

#include <compiler/common/diagnostics/Diagnostic.h>

namespace cpp20::compiler::frontend {

inline constexpr diagnostics::DiagnosticCode EXPECTED_TOKEN{2001};
inline constexpr diagnostics::DiagnosticCode NOT_SUPPORTED_BY_PARSER{2002};
inline constexpr diagnostics::DiagnosticCode UNEXPECTED_BRACE{2003};
inline constexpr diagnostics::DiagnosticCode TOO_MUCH_NESTING{2004};

}  // namespace cpp20::compiler::frontend
