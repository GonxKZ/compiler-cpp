/**
 * @file ABIContract.cpp
 * @brief Implementación del contrato de llamada de x86_64-pc-windows-msvc
 */

#include <compiler/backend/abi/ABIContract.h>

#include <algorithm>
#include <cstdint>

namespace cpp20::compiler::backend::abi {

namespace {

// Los demás tamaños se pasan y se devuelven por dirección
bool fitsInRegister(size_t size) { return size == 1 || size == 2 || size == 4 || size == 8; }

bool isVector(size_t size, size_t alignment) {
    return size >= 16 && size == alignment;  // __m128, __m256
}

}  // namespace

// ============================================================================
// IMPLEMENTACIÓN DE FUNCIONES ESTÁTICAS
// ============================================================================

bool ABIContract::validateFrameLayout(const FrameLayout& layout) {
    // Validar tamaño total
    if (layout.totalSize > MAX_FRAME_SIZE) {
        return false;
    }

    // Validar alineación
    if (!isStackAligned(layout.totalSize)) {
        return false;
    }

    // Validar el espacio de sombra
    if (layout.shadowSpaceSize < SHADOW_SPACE_SIZE) {
        return false;
    }

    // Validar offsets
    if (layout.returnAddressOffset != RETURN_ADDRESS_OFFSET) {
        return false;
    }

    return true;
}

ABIContract::ParameterInfo ABIContract::classifyParameter(size_t size, size_t alignment,
                                                          bool isFloat, bool isSigned) {
    ParameterInfo info(ParameterInfo::Kind::Integer, size, alignment, false, -1, isSigned);

    // Parámetros vectoriales
    if (isVector(size, alignment)) {
        info.kind = ParameterInfo::Kind::Vector;
        return info;
    }

    // Parámetros flotantes
    if (isFloat) {
        info.kind = ParameterInfo::Kind::Float;
        return info;
    }

    // Parámetros agregados (structs, etc.)
    if (!fitsInRegister(size)) {
        info.kind = ParameterInfo::Kind::Aggregate;
        return info;
    }

    // Parámetros enteros normales
    info.kind = ParameterInfo::Kind::Integer;
    return info;
}

ABIContract::ReturnInfo ABIContract::classifyReturn(size_t size, size_t alignment, bool isFloat,
                                                    bool isAggregate) {
    ReturnInfo info;
    info.size = size;

    // Void
    if (size == 0) {
        info.kind = ReturnInfo::Kind::Void;
        return info;
    }

    // Un agregado va en RAX si cabe, aunque sus miembros sean flotantes
    if (isAggregate) {
        info.kind = ReturnInfo::Kind::Integer;
        if (!fitsInRegister(size)) {
            info.kind = ReturnInfo::Kind::Aggregate;
            info.isIndirect = true;
        }
        return info;
    }

    // Retorno vectorial
    if (isVector(size, alignment)) {
        info.kind = ReturnInfo::Kind::Vector;
        return info;
    }

    // Retorno flotante
    if (isFloat) {
        info.kind = ReturnInfo::Kind::Float;
        return info;
    }

    // Retorno entero
    info.kind = ReturnInfo::Kind::Integer;
    return info;
}

size_t ABIContract::stackArgumentsSize(const std::vector<ParameterInfo>& params) {
    size_t size = 0;
    int regCount = 0;

    for (const auto& param : params) {
        if (param.inRegister && regCount < MAX_INTEGER_ARGS_IN_REGS) {
            ++regCount;
        } else {
            size += GENERAL_ALIGNMENT;
        }
    }

    return size;
}

size_t ABIContract::calculateStackSize(const std::vector<ParameterInfo>& params, size_t localSize,
                                       size_t spillSize) {
    size_t stackSize = FRAME_LINK_SIZE + SHADOW_SPACE_SIZE;

    // Múltiplo de 16 para que las variables, que van encima, empiecen alineadas
    const size_t paramStackSize = alignOffset(stackArgumentsSize(params), STACK_ALIGNMENT);

    // Calcular total
    stackSize += paramStackSize;
    stackSize += alignOffset(localSize, GENERAL_ALIGNMENT);
    stackSize += alignOffset(spillSize, GENERAL_ALIGNMENT);

    // Alinear el total
    return alignOffset(stackSize, STACK_ALIGNMENT);
}

std::string ABIContract::getIntegerArgRegister(int index) {
    static const char* registers[] = {"rcx", "rdx", "r8", "r9"};
    if (index >= 0 && index < 4) {
        return registers[index];
    }
    return "";
}

std::string ABIContract::getFloatArgRegister(int index) {
    static const char* registers[] = {"xmm0", "xmm1", "xmm2", "xmm3"};
    if (index >= 0 && index < 4) {
        return registers[index];
    }
    return "";
}

std::string ABIContract::getValidationErrorString(ValidationError error) {
    switch (error) {
        case ValidationError::OK:
            return "OK";
        case ValidationError::INVALID_FRAME_SIZE:
            return "Tamaño de frame inválido";
        case ValidationError::UNALIGNED_STACK:
            return "Stack no alineado correctamente";
        case ValidationError::INVALID_PARAMETER_CLASS:
            return "Clase de parámetro inválida";
        case ValidationError::TOO_MANY_REG_ARGS:
            return "Demasiados argumentos en registros";
        case ValidationError::INVALID_RETURN_CLASS:
            return "Clase de retorno inválida";
        default:
            return "Error desconocido";
    }
}

// ============================================================================
// FUNCIONES AUXILIARES
// ============================================================================

size_t ABIContract::alignOffset(size_t offset, size_t alignment) {
    if (alignment == 0) return offset;
    return (offset + alignment - 1) & ~(alignment - 1);
}

}  // namespace cpp20::compiler::backend::abi
