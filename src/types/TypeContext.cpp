#include <compiler/common/utils/InternalError.h>
#include <compiler/types/TypeContext.h>

#include <string>
#include <string_view>
#include <utility>

namespace cpp20::compiler::types {

namespace {

[[noreturn]] void refuse(std::string_view what, const Type* type) {
    throw utils::InternalError(std::string(what) + ": " + type->toString());
}

}  // namespace

const Type* TypeContext::builtin(TypeKind kind) {
    if (kind > TypeKind::Double) {
        throw utils::InternalError("un tipo hecho de otros no es básico");
    }
    return keep(Type(kind));
}

const Type* TypeContext::pointerTo(const Type* pointee) {
    Type type(TypeKind::Pointer);
    type.inner_ = pointee;
    return keep(std::move(type));
}

const Type* TypeContext::arrayOf(const Type* element, std::optional<std::uint64_t> length) {
    const bool isOpenArray = element->kind() == TypeKind::Array && !element->length();
    if (element->kind() == TypeKind::Void || element->kind() == TypeKind::Function || isOpenArray) {
        refuse("no hay arrays de este tipo", element);
    }
    Type type(TypeKind::Array);
    type.inner_ = element;
    type.length_ = length;
    if (element->unqualified() != element) {
        type.unqualified_ = arrayOf(element->unqualified(), length);
    }
    return keep(std::move(type));
}

const Type* TypeContext::function(const Type* result, std::vector<const Type*> parameters,
                                  bool isVariadic) {
    if (result->kind() == TypeKind::Array || result->kind() == TypeKind::Function) {
        refuse("ninguna función devuelve este tipo", result);
    }
    for (const Type*& parameter : parameters) {
        if (parameter->kind() == TypeKind::Void) {
            refuse("no hay parámetros de este tipo", parameter);
        }
        if (parameter->kind() == TypeKind::Array) {
            parameter = pointerTo(parameter->element());
        } else if (parameter->kind() == TypeKind::Function) {
            parameter = pointerTo(parameter);
        }
        parameter = parameter->unqualified();
    }
    Type type(TypeKind::Function);
    type.inner_ = result;
    type.parameters_ = std::move(parameters);
    type.isVariadic_ = isVariadic;
    return keep(std::move(type));
}

const Type* TypeContext::qualified(const Type* type, bool isConst, bool isVolatile) {
    isConst = isConst || type->isConst();
    isVolatile = isVolatile || type->isVolatile();
    // [dcl.fct]/7: a function has no const of its own.
    if ((isConst == type->isConst() && isVolatile == type->isVolatile()) ||
        type->kind() == TypeKind::Function) {
        return type;
    }
    if (type->kind() == TypeKind::Array) {
        return arrayOf(qualified(type->element(), isConst, isVolatile), type->length());
    }
    // Only a basic type or a pointer gets here.
    Type copy(type->kind());
    copy.inner_ = type->inner_;
    copy.isConst_ = isConst;
    copy.isVolatile_ = isVolatile;
    copy.unqualified_ = type->unqualified();
    return keep(std::move(copy));
}

}  // namespace cpp20::compiler::types
