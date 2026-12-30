#pragma once

#include <compiler/ast/TranslationUnit.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/frontend/lexer/TokenSource.h>
#include <compiler/types/TypeContext.h>

#include <memory>

namespace cpp20::compiler::frontend {

// Blocks and parentheses inside a function. More would need a larger stack, and a program that
// has so many has been written by another one.
inline constexpr int MAX_NESTING = 256;

// Makes the tree of a program. An error does not stop it: it goes on after the statement or the
// declaration that is wrong, which is not in the tree. The expressions still have no type.
std::unique_ptr<ast::TranslationUnit> parse(TokenSource& tokens,
                                            const diagnostics::SourceManager& sources,
                                            types::TypeContext& types,
                                            diagnostics::DiagnosticEngine& diagnostics);

}  // namespace cpp20::compiler::frontend
