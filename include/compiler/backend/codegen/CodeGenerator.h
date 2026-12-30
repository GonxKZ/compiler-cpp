#pragma once

#include <compiler/backend/MachineModule.h>
#include <compiler/ir/IR.h>

namespace cpp20::compiler::backend::codegen {

// Translates a module, after checking it with ir::verify(). It throws an InternalError if there
// is an operation that it does not know: a program with one instruction less does something else.
MachineModule generate(const ir::IRModule& module);

}  // namespace cpp20::compiler::backend::codegen
