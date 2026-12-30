/**
 * @file test_abi_contract.cpp
 * @brief Tests para validar el contrato ABI x86_64-pc-windows-msvc
 */

#include <compiler/backend/abi/ABIContract.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <vector>

using namespace cpp20::compiler::backend::abi;

// ========================================================================
// Tests para clasificación de parámetros
// ========================================================================

TEST(ABIContractTest, ClassifyIntegerParameter) {
    // Test parámetros enteros básicos
    auto param = ABIContract::classifyParameter(4, 4, false, true);  // int32_t
    EXPECT_EQ(param.kind, ABIContract::ParameterInfo::Kind::Integer);
    EXPECT_EQ(param.size, 4u);
    EXPECT_EQ(param.alignment, 4u);
    EXPECT_TRUE(param.isSigned);
}

TEST(ABIContractTest, ClassifyPointerParameter) {
    // Test punteros (64-bit en x64)
    auto param = ABIContract::classifyParameter(8, 8, false, false);  // void*
    EXPECT_EQ(param.kind, ABIContract::ParameterInfo::Kind::Integer);
    EXPECT_EQ(param.size, 8u);
    EXPECT_EQ(param.alignment, 8u);
}

TEST(ABIContractTest, ClassifyFloatParameter) {
    // Test parámetros flotantes
    auto param = ABIContract::classifyParameter(8, 8, true, false);  // double
    EXPECT_EQ(param.kind, ABIContract::ParameterInfo::Kind::Float);
    EXPECT_EQ(param.size, 8u);
    EXPECT_EQ(param.alignment, 8u);
}

TEST(ABIContractTest, ClassifyVectorParameter) {
    // Test parámetros vectoriales
    auto param = ABIContract::classifyParameter(16, 16, true, false);  // __m128
    EXPECT_EQ(param.kind, ABIContract::ParameterInfo::Kind::Vector);
    EXPECT_EQ(param.size, 16u);
    EXPECT_EQ(param.alignment, 16u);
}

TEST(ABIContractTest, ClassifyLargeAggregate) {
    // Test agregados grandes (deben pasar por referencia)
    auto param = ABIContract::classifyParameter(24, 8, false, false);  // struct de 24 bytes
    EXPECT_EQ(param.kind, ABIContract::ParameterInfo::Kind::Aggregate);
    EXPECT_EQ(param.size, 24u);
}

TEST(ABIContractTest, ClassifyAggregatesFromOneToSixteenBytes) {
    // Solo caben en un registro las de 1, 2, 4 y 8 bytes; de las demás se pasa la dirección
    for (size_t size = 1; size <= 16; ++size) {
        const bool fits = size == 1 || size == 2 || size == 4 || size == 8;
        EXPECT_EQ(ABIContract::classifyParameter(size, 1, false).kind,
                  fits ? ABIContract::ParameterInfo::Kind::Integer
                       : ABIContract::ParameterInfo::Kind::Aggregate)
            << size << " bytes";
    }
}

TEST(ABIContractTest, ClassifyIntegerVectorParameter) {
    auto param = ABIContract::classifyParameter(16, 16, false);  // __m128i
    EXPECT_EQ(param.kind, ABIContract::ParameterInfo::Kind::Vector);
}

// ========================================================================
// Tests para clasificación de retornos
// ========================================================================

TEST(ABIContractTest, ClassifyVoidReturn) {
    auto ret = ABIContract::classifyReturn(0, 0, false, false);
    EXPECT_EQ(ret.kind, ABIContract::ReturnInfo::Kind::Void);
    EXPECT_EQ(ret.size, 0u);
    EXPECT_FALSE(ret.isIndirect);
}

TEST(ABIContractTest, ClassifyIntegerReturn) {
    auto ret = ABIContract::classifyReturn(4, 4, false, false);  // int32_t
    EXPECT_EQ(ret.kind, ABIContract::ReturnInfo::Kind::Integer);
    EXPECT_EQ(ret.size, 4u);
    EXPECT_FALSE(ret.isIndirect);
}

TEST(ABIContractTest, ClassifyFloatReturn) {
    auto ret = ABIContract::classifyReturn(8, 8, true, false);  // double
    EXPECT_EQ(ret.kind, ABIContract::ReturnInfo::Kind::Float);
    EXPECT_EQ(ret.size, 8u);
    EXPECT_FALSE(ret.isIndirect);
}

TEST(ABIContractTest, ClassifyAggregateReturn) {
    // Structs pasan por referencia
    auto ret = ABIContract::classifyReturn(16, 8, false, true);  // struct de 16 bytes
    EXPECT_EQ(ret.kind, ABIContract::ReturnInfo::Kind::Aggregate);
    EXPECT_EQ(ret.size, 16u);
    EXPECT_TRUE(ret.isIndirect);
}

TEST(ABIContractTest, ClassifyAggregateReturnsFromOneToSixteenBytes) {
    for (size_t size = 1; size <= 16; ++size) {
        const bool fits = size == 1 || size == 2 || size == 4 || size == 8;
        const auto ret = ABIContract::classifyReturn(size, 1, false, true);
        EXPECT_EQ(ret.kind, fits ? ABIContract::ReturnInfo::Kind::Integer
                                 : ABIContract::ReturnInfo::Kind::Aggregate)
            << size << " bytes";
        EXPECT_EQ(ret.isIndirect, !fits) << size << " bytes";
        EXPECT_EQ(ret.size, size);
    }
}

TEST(ABIContractTest, ClassifyFloatAggregateReturn) {
    // struct { float x; } vuelve en RAX, no en XMM0
    const auto ret = ABIContract::classifyReturn(4, 4, true, true);
    EXPECT_EQ(ret.kind, ABIContract::ReturnInfo::Kind::Integer);
}

TEST(ABIContractTest, ClassifyVectorReturn) {
    // __m128 y __m128i vuelven en XMM0; __m256 y __m256i, en YMM0
    for (const size_t size : {16u, 32u}) {
        for (const bool isFloat : {true, false}) {
            const auto ret = ABIContract::classifyReturn(size, size, isFloat, false);
            EXPECT_EQ(ret.kind, ABIContract::ReturnInfo::Kind::Vector) << size << " bytes";
            EXPECT_FALSE(ret.isIndirect);
        }
    }
}

// ========================================================================
// Tests para registros de argumentos
// ========================================================================

TEST(ABIContractTest, IntegerArgRegisters) {
    EXPECT_EQ(ABIContract::getIntegerArgRegister(0), "rcx");
    EXPECT_EQ(ABIContract::getIntegerArgRegister(1), "rdx");
    EXPECT_EQ(ABIContract::getIntegerArgRegister(2), "r8");
    EXPECT_EQ(ABIContract::getIntegerArgRegister(3), "r9");
    EXPECT_EQ(ABIContract::getIntegerArgRegister(4), "");  // Stack
}

TEST(ABIContractTest, FloatArgRegisters) {
    EXPECT_EQ(ABIContract::getFloatArgRegister(0), "xmm0");
    EXPECT_EQ(ABIContract::getFloatArgRegister(1), "xmm1");
    EXPECT_EQ(ABIContract::getFloatArgRegister(2), "xmm2");
    EXPECT_EQ(ABIContract::getFloatArgRegister(3), "xmm3");
    EXPECT_EQ(ABIContract::getFloatArgRegister(4), "");  // Stack
}

// ========================================================================
// Tests para callee-saved registers
// ========================================================================

TEST(ABIContractTest, CalleeSavedRegisters) {
    // Registros que deben preservarse: RBX, RSI, RDI, RBP, R12-R15
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(3));   // RBX
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(5));   // RBP
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(6));   // RSI
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(7));   // RDI
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(12));  // R12
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(13));  // R13
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(14));  // R14
    EXPECT_TRUE(ABIContract::isCalleeSavedRegister(15));  // R15

    // Registros volátiles
    EXPECT_FALSE(ABIContract::isCalleeSavedRegister(0));  // RAX
    EXPECT_FALSE(ABIContract::isCalleeSavedRegister(1));  // RCX
    EXPECT_FALSE(ABIContract::isCalleeSavedRegister(2));  // RDX
    EXPECT_FALSE(ABIContract::isCalleeSavedRegister(8));  // R8
}

// ========================================================================
// Tests para cálculo de tamaño de stack
// ========================================================================

TEST(ABIContractTest, CalculateStackSize) {
    std::vector<ABIContract::ParameterInfo> params;

    // Función sin parámetros
    size_t size = ABIContract::calculateStackSize(params, 0, 0);
    EXPECT_EQ(size, 48u);  // 8 (return) + 8 (rbp) + 32 (shadow) = 48, aligned to 16 = 48

    // Función con parámetros en registros (no afectan stack)
    params.push_back(ABIContract::ParameterInfo(ABIContract::ParameterInfo::Kind::Integer, 4, 4,
                                                true, 0));  // En RCX

    size = ABIContract::calculateStackSize(params, 0, 0);
    EXPECT_EQ(size, 48u);  // Mismo tamaño

    // Función con parámetros en stack
    params.push_back(ABIContract::ParameterInfo(ABIContract::ParameterInfo::Kind::Integer, 4, 4,
                                                false, -1));  // En stack

    size = ABIContract::calculateStackSize(params, 0, 0);
    EXPECT_EQ(size, 64u);  // 48 + 16 (param aligned) = 64
}

TEST(ABIContractTest, StackSizeCountsLocalsAndSpills) {
    EXPECT_EQ(ABIContract::calculateStackSize({}, 32, 0), 80u);
    EXPECT_EQ(ABIContract::calculateStackSize({}, 0, 32), 80u);
    EXPECT_EQ(ABIContract::calculateStackSize({}, 4, 8), 64u);  // 48 + 8 + 8
}

TEST(ABIContractTest, StackSizeIsAMultipleOfSixteen) {
    const ABIContract::ParameterInfo number(ABIContract::ParameterInfo::Kind::Integer, 4, 4);

    EXPECT_EQ(ABIContract::calculateStackSize({}, 4, 0), 64u);  // 48 + 8 son 56
    // Los argumentos ocupan 16 y no 8, para que las variables empiecen alineadas
    EXPECT_EQ(ABIContract::calculateStackSize({number}, 8, 0), 80u);  // 48 + 16 + 8 son 72
}

TEST(ABIContractTest, EveryStackArgumentTakesEightBytes) {
    using Parameter = ABIContract::ParameterInfo;
    const Parameter number(Parameter::Kind::Integer, 4, 4);
    const Parameter structure(Parameter::Kind::Aggregate, 24, 8);

    // Tres int son 24 bytes, no 12
    EXPECT_EQ(ABIContract::calculateStackSize({number, number, number}, 0, 0), 80u);
    // De una estructura de 24 bytes solo va a la pila su dirección
    EXPECT_EQ(ABIContract::calculateStackSize({structure}, 0, 0), 64u);
}

TEST(ABIContractTest, OnlyFourArgumentsGoInRegisters) {
    const ABIContract::ParameterInfo inRegister(ABIContract::ParameterInfo::Kind::Integer, 8, 8,
                                                true, 0);

    EXPECT_EQ(ABIContract::calculateStackSize(std::vector(4, inRegister), 0, 0), 48u);
    EXPECT_EQ(ABIContract::calculateStackSize(std::vector(5, inRegister), 0, 0), 64u);
}

// ========================================================================
// Tests para validación de frame layout
// ========================================================================

namespace {

// Un marco correcto. Cada prueba de rechazo cambia uno solo de sus campos.
ABIContract::FrameLayout validFrame() {
    ABIContract::FrameLayout layout;
    layout.totalSize = 64;
    layout.localAreaSize = 16;
    layout.shadowSpaceSize = 32;
    layout.returnAddressOffset = 8;
    layout.savedRbpOffset = 0;
    return layout;
}

}  // namespace

TEST(ABIContractTest, ValidateValidFrameLayout) {
    EXPECT_TRUE(ABIContract::validateFrameLayout(validFrame()));
}

TEST(ABIContractTest, ValidateInvalidFrameSize) {
    ABIContract::FrameLayout layout = validFrame();
    layout.totalSize = ABIContract::MAX_FRAME_SIZE + 1;

    EXPECT_FALSE(ABIContract::validateFrameLayout(layout));
}

TEST(ABIContractTest, ValidateUnalignedStack) {
    ABIContract::FrameLayout layout = validFrame();
    layout.totalSize = 72;  // No alineado a 16 bytes

    EXPECT_FALSE(ABIContract::validateFrameLayout(layout));
}

TEST(ABIContractTest, ValidateInvalidShadowSpace) {
    ABIContract::FrameLayout layout = validFrame();
    layout.shadowSpaceSize = 16;  // Debe ser 32

    EXPECT_FALSE(ABIContract::validateFrameLayout(layout));
}

TEST(ABIContractTest, ValidateInvalidReturnAddressOffset) {
    ABIContract::FrameLayout layout = validFrame();
    layout.returnAddressOffset = 0;  // Ahí está el RBP guardado

    EXPECT_FALSE(ABIContract::validateFrameLayout(layout));
}

// ========================================================================
// Tests para alineación de stack
// ========================================================================

TEST(ABIContractTest, StackAlignment) {
    EXPECT_TRUE(ABIContract::isStackAligned(0));
    EXPECT_TRUE(ABIContract::isStackAligned(16));
    EXPECT_TRUE(ABIContract::isStackAligned(32));
    EXPECT_TRUE(ABIContract::isStackAligned(48));

    EXPECT_FALSE(ABIContract::isStackAligned(8));
    EXPECT_FALSE(ABIContract::isStackAligned(24));
    EXPECT_FALSE(ABIContract::isStackAligned(10));
}

// ========================================================================
// Tests para constantes del ABI
// ========================================================================

TEST(ABIContractTest, ABIConstants) {
    EXPECT_EQ(ABIContract::MAX_INTEGER_ARGS_IN_REGS, 4);
    EXPECT_EQ(ABIContract::MAX_FLOAT_ARGS_IN_REGS, 4);
    EXPECT_EQ(ABIContract::SHADOW_SPACE_SIZE, 32u);
    EXPECT_EQ(ABIContract::STACK_ALIGNMENT, 16u);
    EXPECT_EQ(ABIContract::GENERAL_ALIGNMENT, 8u);
}

// ========================================================================
// Tests para mensajes de error de validación
// ========================================================================

TEST(ABIContractTest, ValidationErrorMessages) {
    EXPECT_EQ(ABIContract::getValidationErrorString(ABIContract::ValidationError::OK), "OK");

    EXPECT_EQ(
        ABIContract::getValidationErrorString(ABIContract::ValidationError::INVALID_FRAME_SIZE),
        "Tamaño de frame inválido");

    EXPECT_EQ(ABIContract::getValidationErrorString(ABIContract::ValidationError::UNALIGNED_STACK),
              "Stack no alineado correctamente");
}
