#pragma once

#include <compiler/types/Type.h>

#include <cstdint>
#include <optional>

namespace cpp20::compiler::types {

// What a type takes in Windows x64, whatever the system where the compiler runs is.
struct TargetInfo {
    // In bytes. Nothing for void, functions, arrays without a length and the ones that do not
    // fit in 64 bits.
    static std::optional<std::uint64_t> sizeOf(const Type* type);

    // An internal error for void and functions.
    static std::uint64_t alignmentOf(const Type* type);

    // Of an integer: whether it can be negative.
    static bool isSigned(const Type* type);
};

}  // namespace cpp20::compiler::types
