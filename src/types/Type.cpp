/**
 * @file Type.cpp
 * @brief Clase base de los tipos. Todavía no hay ninguno concreto.
 */

#include <compiler/types/Type.h>

namespace cpp20::compiler::types {

// ========================================================================
// Base Type implementation
// ========================================================================

Type::Type(Kind kind, CVQualifier cv) : kind_(kind), cv_(cv) {}

Type::~Type() = default;

bool Type::equals(const Type* other) const {
    if (!other) return false;
    return kind_ == other->kind_ && cv_ == other->cv_;
}

bool Type::compatible(const Type* other) const {
    // Basic compatibility check
    if (!other) return false;
    return kind_ == other->kind_;
}

}  // namespace cpp20::compiler::types
