#pragma once

#include <compiler/backend/MachineModule.h>

#include <cstdint>
#include <vector>

namespace cpp20::compiler::backend::coff {

// The bytes of the object file (.obj) of a module, which only depend on it. What it cannot
// write yet is an InternalError: data, functions that may repeat and unwind tables.
std::vector<std::uint8_t> writeObject(const MachineModule& module);

}  // namespace cpp20::compiler::backend::coff
