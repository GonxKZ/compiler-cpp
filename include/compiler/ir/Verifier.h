#pragma once

#include <compiler/ir/IR.h>

namespace cpp20::compiler::ir {

// Throws an InternalError that says where, if a module breaks one of these rules:
//
// - Every block ends in a jump or a return, and has no other in the middle.
// - Every value is assigned once, before it is used, whatever the path that gets there.
// - Each operation has the operands and the types that it needs.
void verify(const IRModule& module);

}  // namespace cpp20::compiler::ir
