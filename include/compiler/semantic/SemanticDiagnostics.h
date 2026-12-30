#pragma once

#include <compiler/common/diagnostics/Diagnostic.h>

namespace cpp20::compiler::semantic {

inline constexpr diagnostics::DiagnosticCode NOT_SUPPORTED_BY_SEMANTICS{3002};
inline constexpr diagnostics::DiagnosticCode REDEFINITION{3003};
inline constexpr diagnostics::DiagnosticCode NO_CONVERSION{3004};
inline constexpr diagnostics::DiagnosticCode RETURN_WITHOUT_VALUE{3005};

}  // namespace cpp20::compiler::semantic
