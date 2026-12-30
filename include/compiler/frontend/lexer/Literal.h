#pragma once

#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/frontend/lexer/Token.h>
#include <compiler/types/Type.h>
#include <compiler/types/TypeContext.h>

#include <cstdint>
#include <optional>
#include <span>
#include <string>

namespace cpp20::compiler::frontend {

// What a literal is worth.
struct LiteralValue {
    const types::Type* type = nullptr;
    // Of a number, a character, `true`, `false` or `nullptr`. If it is negative, its 64 bits are
    // the ones of a long long.
    std::uint64_t integer = 0;
    // Of a string, with the 0 at its end.
    std::string bytes;
};

// Reads a literal, or several strings in a row, which are a single one. If it is wrong, or of a
// class that this version does not support, it says so and returns nothing.
//
// The preprocessor and semantic analysis both come here, so that `#if 0x10` and `return 0x10`
// cannot disagree.
std::optional<LiteralValue> readLiteral(std::span<const Token> tokens,
                                        const diagnostics::SourceManager& sources,
                                        types::TypeContext& types,
                                        diagnostics::DiagnosticEngine& diagnostics);

}  // namespace cpp20::compiler::frontend
