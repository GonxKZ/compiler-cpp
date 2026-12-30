#pragma once

#include <compiler/ast/TranslationUnit.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/types/TypeContext.h>

namespace cpp20::compiler::semantic {

// Checks what the grammar cannot say: names, types and conversions. It writes in the tree the
// type of each expression, the value of each literal and a node for each implicit conversion.
//
// If it finds errors, the tree is not complete and nobody can translate it.
void analyze(ast::TranslationUnit& unit, const diagnostics::SourceManager& sources,
             types::TypeContext& types, diagnostics::DiagnosticEngine& diagnostics);

}  // namespace cpp20::compiler::semantic
