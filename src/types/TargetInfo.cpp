#include <compiler/common/utils/InternalError.h>
#include <compiler/types/TargetInfo.h>

#include <limits>

namespace cpp20::compiler::types {

std::optional<std::uint64_t> TargetInfo::sizeOf(const Type* type) {
    switch (type->kind()) {
        case TypeKind::Void:
        case TypeKind::Function:
            return std::nullopt;
        case TypeKind::Bool:
        case TypeKind::Char:
        case TypeKind::SignedChar:
        case TypeKind::UnsignedChar:
        case TypeKind::Char8:
            return 1;
        case TypeKind::Short:
        case TypeKind::UnsignedShort:
        case TypeKind::WChar:
        case TypeKind::Char16:
            return 2;
        case TypeKind::Int:
        case TypeKind::UnsignedInt:
        case TypeKind::Long:  // 8 in Linux
        case TypeKind::UnsignedLong:
        case TypeKind::Char32:
        case TypeKind::Float:
            return 4;
        case TypeKind::LongLong:
        case TypeKind::UnsignedLongLong:
        case TypeKind::Double:
        case TypeKind::Pointer:
        case TypeKind::NullPtr:
            return 8;
        case TypeKind::Array: {
            const std::optional<std::uint64_t> element = sizeOf(type->element());
            const std::optional<std::uint64_t> length = type->length();
            if (!element || !length ||
                *length > std::numeric_limits<std::uint64_t>::max() / *element) {
                return std::nullopt;
            }
            return *element * *length;
        }
        case TypeKind::Reference:
        case TypeKind::Enum:
        case TypeKind::Struct:
            break;
    }
    throw utils::InternalError("nadie ha dicho cuánto ocupa este tipo: " + type->toString());
}

std::uint64_t TargetInfo::alignmentOf(const Type* type) {
    if (type->kind() == TypeKind::Array) {
        return alignmentOf(type->element());
    }
    const std::optional<std::uint64_t> size = sizeOf(type);
    if (!size) {
        throw utils::InternalError("nada de este tipo puede estar en la memoria: " +
                                   type->toString());
    }
    return *size;
}

bool TargetInfo::isSigned(const Type* type) {
    switch (type->kind()) {
        case TypeKind::Char:  // C++ lets each system choose
        case TypeKind::SignedChar:
        case TypeKind::Short:
        case TypeKind::Int:
        case TypeKind::Long:
        case TypeKind::LongLong:
            return true;
        default:
            return false;
    }
}

}  // namespace cpp20::compiler::types
