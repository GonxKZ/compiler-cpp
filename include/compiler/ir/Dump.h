#pragma once

#include <compiler/ir/IR.h>

#include <iosfwd>

namespace cpp20::compiler::ir {

// Writes a module for a person to read. A value has its number and its type:
//
//   function twice -> i32
//     block 0:
//       %1:i32 = load %2:ptr
//       %3:i32 = multiply %1:i32, 2:i32
//       return %3:i32
void dump(const IRModule& module, std::ostream& output);

}  // namespace cpp20::compiler::ir
