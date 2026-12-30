#include <compiler/common/utils/InternalError.h>
#include <compiler/types/Type.h>

#include <string>
#include <string_view>

namespace cpp20::compiler::types {

namespace {

std::string_view nameOf(TypeKind kind) {
    switch (kind) {
        case TypeKind::Void:
            return "void";
        case TypeKind::NullPtr:
            return "nullptr_t";
        case TypeKind::Bool:
            return "bool";
        case TypeKind::Char:
            return "char";
        case TypeKind::SignedChar:
            return "signed char";
        case TypeKind::UnsignedChar:
            return "unsigned char";
        case TypeKind::Short:
            return "short";
        case TypeKind::UnsignedShort:
            return "unsigned short";
        case TypeKind::Int:
            return "int";
        case TypeKind::UnsignedInt:
            return "unsigned int";
        case TypeKind::Long:
            return "long";
        case TypeKind::UnsignedLong:
            return "unsigned long";
        case TypeKind::LongLong:
            return "long long";
        case TypeKind::UnsignedLongLong:
            return "unsigned long long";
        case TypeKind::WChar:
            return "wchar_t";
        case TypeKind::Char8:
            return "char8_t";
        case TypeKind::Char16:
            return "char16_t";
        case TypeKind::Char32:
            return "char32_t";
        case TypeKind::Float:
            return "float";
        case TypeKind::Double:
            return "double";
        case TypeKind::Pointer:
        case TypeKind::Array:
        case TypeKind::Function:
        case TypeKind::Reference:
        case TypeKind::Enum:
        case TypeKind::Struct:
            break;
    }
    throw utils::InternalError("el tipo no tiene un nombre propio: " +
                               std::to_string(static_cast<int>(kind)));
}

std::string qualifiersOf(const Type& type) {
    return std::string(type.isConst() ? "const " : "") + (type.isVolatile() ? "volatile " : "");
}

// C++ writes a type around the name it declares, from the inside to the outside. `inner` is what
// is already written.
std::string declare(const Type& type, std::string inner) {
    switch (type.kind()) {
        case TypeKind::Pointer: {
            std::string qualifiers = qualifiersOf(type);
            if (!qualifiers.empty()) {
                qualifiers = " " + qualifiers.substr(0, qualifiers.size() - 1);
            }
            inner = "*" + qualifiers + inner;
            const TypeKind pointee = type.pointee()->kind();
            // Otherwise the brackets and the parentheses of the pointee would come first.
            if (pointee == TypeKind::Array || pointee == TypeKind::Function) {
                inner = "(" + inner + ")";
            }
            return declare(*type.pointee(), inner);
        }
        case TypeKind::Array:
            inner += "[" + (type.length() ? std::to_string(*type.length()) : "") + "]";
            return declare(*type.element(), inner);
        case TypeKind::Function: {
            std::string parameters;
            for (const Type* parameter : type.parameters()) {
                parameters += (parameters.empty() ? "" : ", ") + parameter->toString();
            }
            if (type.isVariadic()) {
                parameters += parameters.empty() ? "..." : ", ...";
            }
            return declare(*type.result(), inner + "(" + parameters + ")");
        }
        default:
            return qualifiersOf(type) + std::string(nameOf(type.kind())) +
                   (inner.starts_with('(') ? " " : "") + inner;
    }
}

}  // namespace

std::string Type::toString() const { return declare(*this, ""); }

const Type& Type::part(TypeKind expected) const {
    if (kind_ != expected) {
        throw utils::InternalError("el tipo es de otra clase: " + toString());
    }
    return *this;
}

}  // namespace cpp20::compiler::types
