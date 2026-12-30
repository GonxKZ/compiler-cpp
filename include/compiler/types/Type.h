#pragma once

#include <compare>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace cpp20::compiler::types {

enum class TypeKind : std::uint8_t {
    Void,
    NullPtr,

    // Integers. isInteger() needs them together.
    Bool,
    Char,
    SignedChar,
    UnsignedChar,
    Short,
    UnsignedShort,
    Int,
    UnsignedInt,
    Long,
    UnsignedLong,
    LongLong,
    UnsignedLongLong,
    // Level 2 of docs/alcance.md
    WChar,
    Char8,
    Char16,
    Char32,

    // Also of level 2
    Float,
    Double,

    // Made of other types
    Pointer,
    Array,
    Function,
    // Level 2. Nothing builds them yet.
    Reference,
    Enum,
    Struct,
};

// A type of the program. TypeContext makes them, and never two that are equal: to compare two
// types, compare the pointers.
class Type {
public:
    // Only TypeContext has one to move from.
    Type(Type&&) = default;

    TypeKind kind() const { return kind_; }
    bool isInteger() const { return kind_ >= TypeKind::Bool && kind_ <= TypeKind::Char32; }

    // An array is const when its elements are.
    bool isConst() const { return kind_ == TypeKind::Array ? inner_->isConst() : isConst_; }
    bool isVolatile() const {
        return kind_ == TypeKind::Array ? inner_->isVolatile() : isVolatile_;
    }
    // The same type without its own const and volatile. What it points to keeps them.
    const Type* unqualified() const { return unqualified_ == nullptr ? this : unqualified_; }

    // Each of these is an internal error if the type is of another kind.
    const Type* pointee() const { return part(TypeKind::Pointer).inner_; }
    const Type* element() const { return part(TypeKind::Array).inner_; }
    // Nothing for `int a[]`.
    std::optional<std::uint64_t> length() const { return part(TypeKind::Array).length_; }
    const Type* result() const { return part(TypeKind::Function).inner_; }
    std::span<const Type* const> parameters() const { return part(TypeKind::Function).parameters_; }
    // The parameters end with `...`
    bool isVariadic() const { return part(TypeKind::Function).isVariadic_; }

    // As the program would write it: `const char*`, `int (*)[3]`.
    std::string toString() const;

private:
    friend class TypeContext;

    explicit Type(TypeKind kind) : kind_(kind) {}
    friend auto operator<=>(const Type&, const Type&) = default;

    const Type& part(TypeKind expected) const;

    TypeKind kind_;
    bool isConst_ = false;
    bool isVolatile_ = false;
    bool isVariadic_ = false;
    const Type* inner_ = nullptr;
    std::optional<std::uint64_t> length_;
    std::vector<const Type*> parameters_;
    const Type* unqualified_ = nullptr;  // if it is not this one
};

}  // namespace cpp20::compiler::types
