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
    Statement(StatementKind kind, diagnostics::SourceRange range) : kind(kind), range(range) {}
};

// { … }
struct Compound : Statement {
    Compound(diagnostics::SourceRange range, std::span<Statement* const> body)
        : Statement(StatementKind::Compound, range), body(body) {}

    std::span<Statement* const> body;
};

struct Return : Statement {
    Return(diagnostics::SourceRange range, Expression* value)
        : Statement(StatementKind::Return, range), value(value) {}

    Expression* value;  // null in `return;`
};

}  // namespace cpp20::compiler::ast
