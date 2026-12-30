#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/Dump.h>
#include <compiler/ir/IR.h>
#include <compiler/ir/IRBuilder.h>
#include <compiler/ir/Verifier.h>
#include <gtest/gtest.h>

#include <bit>
#include <cstdint>
#include <limits>
#include <sstream>
#include <string>

using namespace cpp20::compiler::ir;
using cpp20::compiler::utils::InternalError;

// The type of the number used to make this call ambiguous.
TEST(IRBuilderTest, MakesAConstantFromAnyIntegerType) {
    for (const IRValue value : {
             IRBuilder::createImmediate(42, IRType::Int32),
             IRBuilder::createImmediate(42U, IRType::Int32),
             IRBuilder::createImmediate(std::int64_t{42}, IRType::Int32),
             IRBuilder::createImmediate(std::uint64_t{42}, IRType::Int32),
             IRBuilder::createImmediate(static_cast<char>(42), IRType::Int32),
         }) {
        EXPECT_EQ(value, (IRValue{.type = IRType::Int32, .constant = 42}));
    }
    EXPECT_EQ(IRBuilder::createImmediate(true, IRType::Int8).constant, 1);
}

TEST(IRBuilderTest, AConstantKeepsTheBitsThatFit) {
    constexpr auto BIGGEST = std::numeric_limits<std::uint64_t>::max();
    EXPECT_EQ(IRBuilder::createImmediate(0x1FF, IRType::Int8).constant, -1);
    EXPECT_EQ(IRBuilder::createImmediate(0x17FFF, IRType::Int16).constant, 0x7FFF);
    EXPECT_EQ(IRBuilder::createImmediate(4'294'967'295, IRType::Int32).constant, -1);
    EXPECT_EQ(IRBuilder::createImmediate(4'294'967'295, IRType::Int64).constant, 4'294'967'295);
    EXPECT_EQ(IRBuilder::createImmediate(BIGGEST, IRType::Int64).constant, -1);
    EXPECT_EQ(IRBuilder::createImmediate(BIGGEST, IRType::Pointer).constant, -1);
    EXPECT_THROW(IRBuilder::createImmediate(0, IRType::Void), InternalError);
}

// int sum() { int i = 0; int total = 0; while (i < 10) { total = total + i; i = i + 1; } … }
TEST(IRBuilderTest, BuildsALoopWithItsVariablesInMemory) {
    IRModule module;
    IRFunction& function = module.functions.emplace_back();
    function.name = "sum";
    function.result = IRType::Int32;

    IRBuilder builder(function);
    const std::uint32_t start = builder.createBlock();
    const std::uint32_t condition = builder.createBlock();
    const std::uint32_t body = builder.createBlock();
    const std::uint32_t end = builder.createBlock();
    const IRValue zero = IRBuilder::createImmediate(0, IRType::Int32);

    builder.setBlock(start);
    const IRValue i = builder.createAlloca(4, 4);
    const IRValue total = builder.createAlloca(4, 4);
    builder.createStore(zero, i);
    builder.createStore(zero, total);
    EXPECT_FALSE(builder.isBlockFinished());
    builder.createJump(condition);
    EXPECT_TRUE(builder.isBlockFinished());

    builder.setBlock(condition);
    EXPECT_FALSE(builder.isBlockFinished());
    const IRValue isInside =
        builder.createBinary(IROpcode::SignedLess, builder.createLoad(IRType::Int32, i),
                             IRBuilder::createImmediate(10, IRType::Int32));
    builder.createBranch(isInside, body, end);

    builder.setBlock(body);
    const IRValue oldTotal = builder.createLoad(IRType::Int32, total);
    const IRValue current = builder.createLoad(IRType::Int32, i);
    builder.createStore(builder.createBinary(IROpcode::Add, oldTotal, current), total);
    builder.createStore(
        builder.createBinary(IROpcode::Add, current, IRBuilder::createImmediate(1, IRType::Int32)),
        i);
    builder.createJump(condition);

    builder.setBlock(end);
    builder.createReturn(builder.createLoad(IRType::Int32, total));

    EXPECT_NO_THROW(verify(module));
    std::ostringstream text;
    dump(module, text);
    EXPECT_EQ(text.str(),
              "function sum -> i32\n"
              "  block 0:\n"
              "    %1:ptr = alloca 4 bytes, alignment 4\n"
              "    %2:ptr = alloca 4 bytes, alignment 4\n"
              "    store 0:i32, %1:ptr\n"
              "    store 0:i32, %2:ptr\n"
              "    jump block 1\n"
              "  block 1:\n"
              "    %3:i32 = load %1:ptr\n"
              "    %4:i8 = signed-less %3:i32, 10:i32\n"
              "    branch %4:i8, block 2, block 3\n"
              "  block 2:\n"
              "    %5:i32 = load %2:ptr\n"
              "    %6:i32 = load %1:ptr\n"
              "    %7:i32 = add %5:i32, %6:i32\n"
              "    store %7:i32, %2:ptr\n"
              "    %8:i32 = add %6:i32, 1:i32\n"
              "    store %8:i32, %1:ptr\n"
              "    jump block 1\n"
              "  block 3:\n"
              "    %9:i32 = load %2:ptr\n"
              "    return %9:i32\n");
}

TEST(IRBuilderTest, ConvertsAndReturnsNothing) {
    IRModule module;
    IRFunction& function = module.functions.emplace_back();
    function.name = "f";
    IRBuilder builder(function);
    builder.setBlock(builder.createBlock());
    const IRValue small = builder.createConversion(
        IROpcode::Truncate, IRBuilder::createImmediate(-2, IRType::Int64), IRType::Int8);
    builder.createConversion(IROpcode::ZeroExtend, small, IRType::Int32);
    builder.createReturn();

    EXPECT_NO_THROW(verify(module));
    std::ostringstream text;
    dump(module, text);
    EXPECT_EQ(text.str(),
              "function f -> void\n"
              "  block 0:\n"
              "    %1:i8 = truncate -2:i64\n"
              "    %2:i32 = zero-extend %1:i8\n"
              "    return\n");
}

TEST(IRTest, RefusesATypeOrAnOperationThatDoesNotExist) {
    EXPECT_THROW(nameOf(std::bit_cast<IRType>(std::uint8_t{200})), InternalError);
    EXPECT_THROW(nameOf(std::bit_cast<IROpcode>(std::uint8_t{200})), InternalError);
    EXPECT_THROW(shapeOf(std::bit_cast<IROpcode>(std::uint8_t{200})), InternalError);
}
