/**
 * @file FrameBuilder.cpp
 * @brief Constructor de frames de pila para x86_64
 */

#include <compiler/backend/abi/ABIContract.h>
#include <compiler/backend/frame/FrameBuilder.h>

#include <algorithm>

namespace cpp20::compiler::backend {

// ========================================================================
// FrameBuilder implementation
// ========================================================================

FrameBuilder::FrameBuilder() = default;

FrameLayout FrameBuilder::buildFrameLayout(const std::vector<ParameterInfo>& params,
                                           size_t localSize, size_t spillSize) {
    using abi::ABIContract;

    FrameLayout layout;
    layout.totalSize = ABIContract::calculateStackSize(params, localSize, spillSize);
    layout.parameterAreaSize = ABIContract::stackArgumentsSize(params);
    layout.localAreaSize = localSize;
    layout.spillAreaSize = spillSize;
    layout.returnAddressOffset = ABIContract::RETURN_ADDRESS_OFFSET;
    layout.savedRbpOffset = 0;

    return layout;
}

std::vector<ParameterInfo> FrameBuilder::classifyParameters(
    const std::vector<std::pair<size_t, size_t>>& paramSizes) {
    std::vector<ParameterInfo> params;

    for (size_t i = 0; i < paramSizes.size(); ++i) {
        const auto& [size, alignment] = paramSizes[i];

        // Crear parámetro (simplificado - todos como enteros por ahora)
        ParameterInfo paramInfo(ParameterInfo::Kind::Integer, size, alignment, false, -1, false);

        // Asignar registro si está disponible
        if (i < 4) {
            paramInfo.inRegister = true;
            paramInfo.registerIndex = static_cast<int>(i);
        }

        params.push_back(paramInfo);
    }

    return params;
}

size_t FrameBuilder::calculateSpillSize(const std::vector<bool>& calleeSavedUsed) {
    size_t spillSize = 0;

    // Callee-saved registers that might need spilling
    std::vector<int> calleeSaved = {3, 6, 7, 12, 13, 14, 15};  // RBX, RSI, RDI, R12-R15

    for (size_t i = 0; i < calleeSaved.size() && i < calleeSavedUsed.size(); ++i) {
        if (calleeSavedUsed[i]) {
            spillSize += 8;  // 8 bytes per register
        }
    }

    return spillSize;
}

bool FrameBuilder::validateFrame(const FrameLayout& layout) {
    return abi::ABIContract::validateFrameLayout(layout);
}

}  // namespace cpp20::compiler::backend
