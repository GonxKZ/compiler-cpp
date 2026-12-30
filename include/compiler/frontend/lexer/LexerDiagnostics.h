#pragma once

#include <compiler/common/diagnostics/Diagnostic.h>

namespace cpp20::compiler::frontend {

inline constexpr diagnostics::DiagnosticCode UNKNOWN_CHARACTER{1001};
inline constexpr diagnostics::DiagnosticCode NOT_SUPPORTED_BY_LEXER{1002};
inline constexpr diagnostics::DiagnosticCode UNTERMINATED_COMMENT{1003};
inline constexpr diagnostics::DiagnosticCode UNTERMINATED_LITERAL{1004};
inline constexpr diagnostics::DiagnosticCode BAD_RAW_DELIMITER{1005};
inline constexpr diagnostics::DiagnosticCode BAD_NUMBER{1006};
inline constexpr diagnostics::DiagnosticCode UNKNOWN_SUFFIX{1007};
inline constexpr diagnostics::DiagnosticCode NUMBER_TOO_BIG{1008};
inline constexpr diagnostics::DiagnosticCode BAD_CHARACTER_LITERAL{1009};
inline constexpr diagnostics::DiagnosticCode BAD_ESCAPE{1010};

}  // namespace cpp20::compiler::frontend
