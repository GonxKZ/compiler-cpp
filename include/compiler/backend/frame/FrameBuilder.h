#pragma once

#include <compiler/backend/frame/FrameLayout.h>

#include <cstddef>
#include <utility>
#include <vector>

namespace cpp20::compiler::backend {

using ParameterInfo = abi::ABIContract::ParameterInfo;

/**
 * @brief Constructor de frames de pila para x86_64
 *
 * Responsable de:
 * - Calcular layouts de stack frames
 * - Asignar posiciones de spills
 * - Gestionar convenciones de llamada
 * - Validar frames generados
 */
class FrameBuilder {
public:
    FrameBuilder();

    /**
     * @brief Construye el layout de un frame
     *
     * Los parámetros son los de ABIContract::calculateStackSize, que fija el tamaño.
     */
    FrameLayout buildFrameLayout(const std::vector<ParameterInfo>& params, size_t localSize,
                                 size_t spillSize);

    /**
     * @brief Da un registro a los cuatro primeros parámetros y deja los demás en la pila
     *
     * Toma todos por enteros o punteros: a los float y double todavía no les da el suyo,
     * de XMM0 a XMM3.
     *
     * @param paramSizes Vector de (size, alignment) para cada parámetro
     * @return Información clasificada de parámetros
     */
    std::vector<ParameterInfo> classifyParameters(
        const std::vector<std::pair<size_t, size_t>>& paramSizes);

    /**
     * @brief Calcula el tamaño necesario para spills
     * @param calleeSavedUsed Vector indicando qué callee-saved se usan
     * @return Tamaño total para spills
     */
    size_t calculateSpillSize(const std::vector<bool>& calleeSavedUsed);

    /**
     * @brief Valida un layout de frame
     * @param layout Layout a validar
     * @return true si es válido
     */
    bool validateFrame(const FrameLayout& layout);
};

}  // namespace cpp20::compiler::backend
