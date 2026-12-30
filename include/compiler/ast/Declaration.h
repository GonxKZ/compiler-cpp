#pragma once

#include <compiler/ast/Statement.h>
#include <compiler/common/diagnostics/SourceLocation.h>
#include <compiler/types/Type.h>

#include <cstdint>
#include <string_view>

namespace cpp20::compiler::ast {

enum class DeclarationKind : std::uint8_t {
    Function,
};

struct Declaration {
    DeclarationKind kind;
    diagnostics::SourceRange range;
    std::string_view name;
    diagnostics::SourceLocation nameLocation;
    const types::Type* type;

protected:
    Declaration(DeclarationKind kind, diagnostics::SourceRange range, std::string_view name,
                diagnostics::SourceLocation nameLocation, const types::Type* type)
        : kind(kind), range(range), name(name), nameLocation(nameLocation), type(type) {}
};

struct Function : Declaration {
    Function(diagnostics::SourceRange range, std::string_view name,
             diagnostics::SourceLocation nameLocation, const types::Type* type, Compound* body)
        : Declaration(DeclarationKind::Function, range, name, nameLocation, type), body(body) {}

    Compound* body;
};

}  // namespace cpp20::compiler::ast
