#pragma once

#include <compiler/backend/coff/COFFTypes.h>

#include <cstdint>
#include <vector>

namespace cpp20::compiler::backend::coff {

// The bytes of an object file with these sections and these symbols. They depend on nothing
// else: the date of the file is always 0. What the format has no room for is an InternalError.
std::vector<std::uint8_t> writeCOFF(const COFFObject& object);

}  // namespace cpp20::compiler::backend::coff
