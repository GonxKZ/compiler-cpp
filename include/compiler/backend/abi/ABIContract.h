#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace cpp20::compiler::backend::abi {

/**
 * @brief Contrato de llamada de x86_64-pc-windows-msvc
 *
 * Clasifica los argumentos y el resultado, y dice cuánta pila reserva una función.
 * Quien da un registro a cada argumento es FrameBuilder, de momento solo a los enteros
 * y a los punteros.
 *
 * Referencia: https://learn.microsoft.com/en-us/cpp/build/x64-calling-convention
 */
class ABIContract {
public:
    // ========================================================================
    // CONSTANTES DEL ABI
    // ========================================================================

    // Registros de paso de argumentos (orden específico)
    static constexpr int MAX_INTEGER_ARGS_IN_REGS = 4;
    static constexpr int MAX_FLOAT_ARGS_IN_REGS = 4;

    enum class ArgRegister {
        RCX = 0,  // Primer argumento entero
        RDX = 1,  // Segundo argumento entero
        R8 = 2,   // Tercer argumento entero
        R9 = 3    // Cuarto argumento entero
    };

    enum class FloatArgRegister {
        XMM0 = 0,  // Primer argumento flotante
        XMM1 = 1,  // Segundo argumento flotante
        XMM2 = 2,  // Tercer argumento flotante
        XMM3 = 3   // Cuarto argumento flotante
    };

    // Registros que deben preservarse (callee-saved)
    static constexpr uint16_t CALLEE_SAVED_REGS = (1 << 3) |   // RBX
                                                  (1 << 6) |   // RSI
                                                  (1 << 7) |   // RDI
                                                  (1 << 12) |  // R12
                                                  (1 << 13) |  // R13
                                                  (1 << 14) |  // R14
                                                  (1 << 15) |  // R15
                                                  (1 << 5) |   // RBP
                                                  (1 << 4);    // RSP (implícitamente)

    // Shadow space (espacio de sombra) - 32 bytes
    static constexpr size_t SHADOW_SPACE_SIZE = 32;

    // Dirección de retorno, que guarda `call`, y RBP, que guarda el prólogo
    static constexpr size_t FRAME_LINK_SIZE = 16;
    static constexpr size_t RETURN_ADDRESS_OFFSET = 8;

    // Alineaciones requeridas
    static constexpr size_t STACK_ALIGNMENT = 16;
    static constexpr size_t GENERAL_ALIGNMENT = 8;

    // ========================================================================
    // ESTRUCTURAS DE DATOS DEL ABI
    // ========================================================================

    /**
     * @brief Información de un parámetro para paso de argumentos
     */
    struct ParameterInfo {
        enum class Kind {
            Integer,   // Enteros, punteros y structs de 1, 2, 4 u 8 bytes
            Float,     // Float/double
            Vector,    // __m128, __m256: se pasa su dirección
            Aggregate  // Structs, unions y clases de otro tamaño: se pasa su dirección
        };

        Kind kind;
        size_t size;        // Tamaño en bytes
        size_t alignment;   // Alineación requerida
        bool isSigned;      // Para enteros
        bool inRegister;    // Si se pasa en registro
        int registerIndex;  // Índice del registro (-1 si stack)

        ParameterInfo(Kind k, size_t sz, size_t align, bool reg = false, int regIdx = -1,
                      bool sign = false)
            : kind(k),
              size(sz),
              alignment(align),
              isSigned(sign),
              inRegister(reg),
              registerIndex(regIdx) {}
    };

    /**
     * @brief Información de retorno de función
     */
    struct ReturnInfo {
        enum class Kind {
            Void,
            Integer,   // RAX
            Float,     // XMM0
            Vector,    // XMM0/YMM0
            Aggregate  // Struct/union/class (paso por referencia)
        };

        Kind kind;
        size_t size;
        bool isIndirect;  // Retorno por referencia
        ParameterInfo::Kind underlyingKind;

        ReturnInfo(Kind k = Kind::Void, size_t sz = 0, bool indirect = false)
            : kind(k), size(sz), isIndirect(indirect) {}
    };

    /**
     * @brief Información de layout de stack frame
     */
    struct FrameLayout {
        size_t totalSize;          // Lo que devuelve calculateStackSize
        size_t parameterAreaSize;  // Argumentos en pila, sin el espacio de sombra
        size_t localAreaSize;      // Área de variables locales
        size_t spillAreaSize;      // Área de spills de registros
        size_t shadowSpaceSize;    // Espacio de sombra (32 bytes)

        // Offsets desde donde apunta RSP justo después de `push rbp`
        size_t returnAddressOffset;  // Offset de return address
        size_t savedRbpOffset;       // Offset de RBP guardado

        FrameLayout()
            : totalSize(0),
              parameterAreaSize(0),
              localAreaSize(0),
              spillAreaSize(0),
              shadowSpaceSize(SHADOW_SPACE_SIZE),
              returnAddressOffset(0),
              savedRbpOffset(0) {}
    };

    // ========================================================================
    // FUNCIONES DE VALIDACIÓN DEL ABI
    // ========================================================================

    /**
     * @brief Valida que un layout de frame cumpla con el ABI
     */
    static bool validateFrameLayout(const FrameLayout& layout);

    /**
     * @brief Determina cómo pasar un parámetro según el ABI
     */
    static ParameterInfo classifyParameter(size_t size, size_t alignment, bool isFloat,
                                           bool isSigned = false);

    /**
     * @brief Determina cómo retornar un valor según el ABI
     */
    static ReturnInfo classifyReturn(size_t size, size_t alignment, bool isFloat, bool isAggregate);

    /**
     * @brief Bytes de los argumentos que no van en registros
     *
     * Cada uno ocupa 8, lleve el valor o su dirección. No cuenta el espacio de sombra.
     */
    static size_t stackArgumentsSize(const std::vector<ParameterInfo>& params);

    /**
     * @brief Calcula el tamaño del marco de pila de una función
     *
     * Mide desde la dirección de retorno, incluida, hasta donde queda RSP al
     * terminar el prólogo. De arriba abajo: dirección de retorno y RBP guardado,
     * registros guardados, variables locales, argumentos en pila y espacio de sombra.
     *
     * Es múltiplo de 16 porque RSP lo es antes de cada `call`: con este tamaño, lo
     * sigue siendo en las llamadas que hace la función.
     *
     * @param params Argumentos de la llamada que más pila ocupa de las que hace
     * @param localSize Bytes de variables locales, incluidas las copias de lo que se
     *                  pasa por dirección
     * @param spillSize Bytes de registros guardados
     */
    static size_t calculateStackSize(const std::vector<ParameterInfo>& params, size_t localSize,
                                     size_t spillSize);

    /**
     * @brief Verifica alineación de stack
     */
    static bool isStackAligned(size_t offset) { return (offset % STACK_ALIGNMENT) == 0; }

    /**
     * @brief Obtiene el registro para un argumento entero
     */
    static std::string getIntegerArgRegister(int index);

    /**
     * @brief Obtiene el registro para un argumento flotante
     */
    static std::string getFloatArgRegister(int index);

    /**
     * @brief Verifica si un registro debe preservarse
     */
    static bool isCalleeSavedRegister(int registerIndex) {
        return (CALLEE_SAVED_REGS & (1 << registerIndex)) != 0;
    }

    /**
     * @brief Alinea un offset al siguiente límite
     */
    static size_t alignOffset(size_t offset, size_t alignment);

    // ========================================================================
    // CONSTANTES DE VALIDACIÓN
    // ========================================================================

    // Límites del ABI
    static constexpr size_t MAX_STACK_ARGS = 4;           // Máximo args en registros
    static constexpr size_t MAX_FRAME_SIZE = 0x7FFFFFFF;  // 2GB límite teórico

    // Códigos de error para validación
    enum class ValidationError {
        OK = 0,
        INVALID_FRAME_SIZE,
        UNALIGNED_STACK,
        INVALID_PARAMETER_CLASS,
        TOO_MANY_REG_ARGS,
        INVALID_RETURN_CLASS
    };

    /**
     * @brief Obtiene descripción de un error de validación
     */
    static std::string getValidationErrorString(ValidationError error);
};

}  // namespace cpp20::compiler::backend::abi
