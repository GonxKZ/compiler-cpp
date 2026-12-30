#pragma once

#include <compiler/ast/Expression.h>
#include <compiler/common/diagnostics/SourceLocation.h>

#include <cstdint>
#include <span>

namespace cpp20::compiler::ast {

enum class StatementKind : std::uint8_t {
    Compound,
    Return,
};

struct Statement {
    StatementKind kind;
    diagnostics::SourceRange range;

protected:
    Statement(StatementKind theKind, diagnostics::SourceRange theRange)
        : kind(theKind), range(theRange) {}
};

// { … }
struct Compound : Statement {
    Compound(diagnostics::SourceRange theRange, std::span<Statement* const> theBody)
        : Statement(StatementKind::Compound, theRange), body(theBody) {}

    std::span<Statement* const> body;
};

struct Return : Statement {
    Return(diagnostics::SourceRange theRange, Expression* theValue)
        : Statement(StatementKind::Return, theRange), value(theValue) {}

    Expression* value;  // null in `return;`
};

}  // namespace cpp20::compiler::ast
