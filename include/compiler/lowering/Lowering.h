#pragma once

#include <compiler/ast/TranslationUnit.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/ir/IR.h>

#include <optional>

namespace cpp20::compiler::lowering {

// Translates the tree of a correct program. Nothing if it has a part that cannot be translated
// yet, which is not a mistake of the program: the error says which one.
std::optional<ir::IRModule> lower(const ast::TranslationUnit& unit,
                                  diagnostics::DiagnosticEngine& diagnostics);

}  // namespace cpp20::compiler::lowering
