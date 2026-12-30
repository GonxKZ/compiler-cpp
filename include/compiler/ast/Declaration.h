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
    Declaration(DeclarationKind theKind, diagnostics::SourceRange theRange,
                std::string_view theName, diagnostics::SourceLocation theNameLocation,
                const types::Type* theType)
        : kind(theKind),
          range(theRange),
          name(theName),
          nameLocation(theNameLocation),
          type(theType) {}
};

struct Function : Declaration {
    Function(diagnostics::SourceRange theRange, std::string_view theName,
             diagnostics::SourceLocation theNameLocation, const types::Type* theType,
             Compound* theBody)
        : Declaration(DeclarationKind::Function, theRange, theName, theNameLocation, theType),
          body(theBody) {}

    Compound* body;
};

}  // namespace cpp20::compiler::ast
