#pragma once

#include <compiler/types/Type.h>

#include <cstdint>
#include <optional>
#include <set>
#include <vector>

namespace cpp20::compiler::types {

// Owns every type of a translation unit. Asking twice for a type gives the same pointer.
//
// It does not check the program: a type that C++ does not have, such as an array of functions,
// is an internal error, and semantic analysis has to report it before.
class TypeContext {
public:
    // One without parts: void, the integers and, in level 2, the ones with decimals.
    const Type* builtin(TypeKind kind);

    const Type* pointerTo(const Type* pointee);
    // Without a length, `T[]`.
    const Type* arrayOf(const Type* element, std::optional<std::uint64_t> length);
    // Changes the parameters as [dcl.fct]/5 says: an array or a function is a pointer, and the
    // const of the parameter itself does not count.
    const Type* function(const Type* result, std::vector<const Type*> parameters, bool isVariadic);

    // Adds const or volatile to a type. In an array, to its elements.
    const Type* qualified(const Type* type, bool isConst, bool isVolatile);

private:
    const Type* keep(Type type) { return &*types_.insert(std::move(type)).first; }

    // A set does not move what it has.
    std::set<Type> types_;
};

}  // namespace cpp20::compiler::types
