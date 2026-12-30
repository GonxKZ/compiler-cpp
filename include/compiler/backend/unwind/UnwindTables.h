#pragma once

#include <compiler/backend/MachineModule.h>

namespace cpp20::compiler::backend::unwind {

// Whether Windows needs a table to leave a function from the middle. Without one, it takes for
// granted that the function has not moved the stack or changed a register that the caller uses.
bool needsTable(const MachineFunction& function);

}  // namespace cpp20::compiler::backend::unwind
