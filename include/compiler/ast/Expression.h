#pragma once

#include <compiler/common/diagnostics/SourceLocation.h>
#include <compiler/frontend/lexer/Token.h>
#include <compiler/types/Type.h>

#include <cstdint>
#include <span>
#include <string_view>

// The tree of a program. TranslationUnit keeps the nodes, and each hierarchy (expressions,
// statements and declarations) has a `kind` that says which structure a node is.
namespace cpp20::compiler::ast {

enum class ExpressionKind : std::uint8_t {
    Literal,
    ImplicitConversion,
};

struct Expression {
    ExpressionKind kind;
    diagnostics::SourceRange range;
    // The parser leaves it empty, and semantic analysis fills it in.
    const types::Type* type = nullptr;

protected:
    Expression(ExpressionKind theKind, diagnostics::SourceRange theRange)
        : kind(theKind), range(theRange) {}
};

struct Literal : Expression {
    Literal(diagnostics::SourceRange theRange, std::span<const frontend::Token> theTokens)
        : Expression(ExpressionKind::Literal, theRange), tokens(theTokens) {}

    // One, or several strings in a row.
    std::span<const frontend::Token> tokens;
    // Its value, from semantic analysis. frontend::LiteralValue explains both.
    std::uint64_t integer = 0;
    std::string_view bytes;
};

// The value of another expression in the type of this one, where the program does not ask for
// it. In `long f() { return 1; }` there is one around the 1.
struct ImplicitConversion : Expression {
    ImplicitConversion(Expression* theOperand, const types::Type* target)
        : Expression(ExpressionKind::ImplicitConversion, theOperand->range), operand(theOperand) {
        type = target;
    }

    Expression* operand;
};

}  // namespace cpp20::compiler::ast
