#pragma once

#include <compiler/ast/TranslationUnit.h>
#include <compiler/common/diagnostics/SourceManager.h>

#include <iosfwd>

namespace cpp20::compiler::ast {

// Writes a tree for a person to read, one node in each line:
//
//   TranslationUnit
//     Function main «int ()» <ret42.cpp:1:1-1:26>
//       Compound <ret42.cpp:1:12-1:26>
//         Return <ret42.cpp:1:14-1:24>
//           Literal 42 «int» <ret42.cpp:1:21-1:23>
void dump(const TranslationUnit& unit, const diagnostics::SourceManager& sources,
          std::ostream& output);

}  // namespace cpp20::compiler::ast
