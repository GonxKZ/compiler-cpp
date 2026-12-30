#include <compiler/backend/codegen/CodeGenerator.h>
#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/IRBuilder.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <limits>
#include <string>
#include <vector>

#include "execute.h"

using namespace cpp20::compiler::backend;
using namespace cpp20::compiler::ir;
using cpp20::compiler::utils::InternalError;
using testing::HasSubstr;

namespace {

IRModule moduleThatReturns(std::int64_t number, IRType type) {
    IRModule module;
    IRFunction& function = module.functions.emplace_back();
    function.name = "f";
    function.result = type;
    IRBuilder builder(function);
    builder.setBlock(builder.createBlock());
    builder.createReturn(IRBuilder::createImmediate(number, type));
    return module;
}

std::string problemOf(const IRModule& module) {
    try {
        codegen::generate(module);
        return "";
    } catch (const InternalError& error) {
        return error.what();
    }
}

// Adds an instruction of each kind, with the operands it needs.
void addExample(IROpcode opcode, IRBuilder& builder) {
    const IRValue number = IRBuilder::createImmediate(1, IRType::Int32);
    const IRValue address = IRBuilder::createImmediate(0, IRType::Pointer);
    switch (shapeOf(opcode)) {
        case IRShape::Alloca:
            builder.createAlloca(4, 4);
            return;
        case IRShape::Load:
            builder.createLoad(IRType::Int32, address);
            return;
        case IRShape::Store:
            builder.createStore(number, address);
            return;
        case IRShape::Arithmetic:
        case IRShape::Comparison:
            builder.createBinary(opcode, number, number);
            return;
        case IRShape::PointerAdd:
            builder.createBinary(opcode, address, IRBuilder::createImmediate(4, IRType::Int64));
            return;
        case IRShape::Truncation:
            builder.createConversion(opcode, number, IRType::Int8);
            return;
        case IRShape::Extension:
            builder.createConversion(opcode, number, IRType::Int64);
            return;
        case IRShape::Jump:
            builder.createJump(0);
            return;
        case IRShape::Branch:
            builder.createBranch(IRBuilder::createImmediate(1, IRType::Int8), 0, 0);
            return;
        case IRShape::Return:
            builder.createReturn(number);
            return;
    }
}

}  // namespace

TEST(CodeGeneratorTest, TranslatesTheFirstProgram) {
    const MachineModule module = codegen::generate(moduleThatReturns(42, IRType::Int32));
    ASSERT_EQ(module.functions.size(), 1u);
    const MachineFunction& function = module.functions[0];
    EXPECT_EQ(function.name, "f");
    // mov eax, 42; ret
    EXPECT_EQ(function.code, (std::vector<std::uint8_t>{0xB8, 42, 0, 0, 0, 0xC3}));
    EXPECT_EQ(function.prologSize, 0u);
    EXPECT_TRUE(function.unwindOperations.empty());
    EXPECT_TRUE(function.isExternal);
}

TEST(CodeGeneratorTest, ReturnsAnyConstantOfAnySize) {
    const auto check = []<typename Integer>(Integer /*example*/, IRType type) {
        using Limits = std::numeric_limits<Integer>;
        for (const Integer number :
             {Integer{0}, Integer{1}, Integer{-1}, Integer{42}, Limits::min(), Limits::max()}) {
            const MachineModule module = codegen::generate(moduleThatReturns(number, type));
            EXPECT_EQ(codegen::execute<Integer>(module.functions[0].code), number);
        }
    };
    check(std::int8_t{}, IRType::Int8);
    check(std::int16_t{}, IRType::Int16);
    check(std::int32_t{}, IRType::Int32);
    check(std::int64_t{}, IRType::Int64);
}

TEST(CodeGeneratorTest, RefusesEveryOtherOperation) {
    for (int number = 0; number < static_cast<int>(IROpcode::Return); ++number) {
        const auto opcode = static_cast<IROpcode>(number);
        IRModule module;
        IRFunction& function = module.functions.emplace_back();
        function.name = "f";
        function.result = IRType::Int32;
        IRBuilder builder(function);
        builder.setBlock(builder.createBlock());
        addExample(opcode, builder);
        if (!builder.isBlockFinished()) {
            builder.createReturn(IRBuilder::createImmediate(0, IRType::Int32));
        }
        EXPECT_THAT(problemOf(module),
                    HasSubstr("no sabe traducir «" + std::string(nameOf(opcode)) + "»"));
    }
}

TEST(CodeGeneratorTest, ChecksTheModuleBeforeTranslatingIt) {
    IRModule module = moduleThatReturns(42, IRType::Int32);
    module.functions[0].blocks[0].instructions.clear();
    EXPECT_THAT(problemOf(module), HasSubstr("la IR de «f» está mal"));
}
