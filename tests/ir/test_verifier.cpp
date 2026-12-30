#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/IR.h>
#include <compiler/ir/IRBuilder.h>
#include <compiler/ir/Verifier.h>
#include <gtest/gtest.h>

#include <functional>
#include <string>
#include <string_view>
#include <vector>

using namespace cpp20::compiler::ir;

namespace {

constexpr IRValue ONE{.type = IRType::Int32, .constant = 1};
constexpr IRValue BYTE{.type = IRType::Int8, .constant = 1};
constexpr IRValue ADDRESS{.type = IRType::Pointer, .constant = 0};

// What the verifier says of a function that returns an Int32. Nothing if it is right.
std::string problemOf(const std::function<void(IRFunction&, IRBuilder&)>& build) {
    IRModule module;
    IRFunction& function = module.functions.emplace_back();
    function.name = "f";
    function.result = IRType::Int32;
    IRBuilder builder(function);
    builder.setBlock(builder.createBlock());
    build(function, builder);
    try {
        verify(module);
        return "";
    } catch (const cpp20::compiler::utils::InternalError& error) {
        return error.what();
    }
}

IRInstruction& last(IRFunction& function) { return function.blocks.back().instructions.back(); }

}  // namespace

TEST(VerifierTest, AcceptsAValueThatArrivesByEveryPath) {
    EXPECT_EQ(problemOf([](IRFunction&, IRBuilder& builder) {
                  const auto left = builder.createBlock();
                  const auto right = builder.createBlock();
                  const auto end = builder.createBlock();
                  const IRValue sum = builder.createBinary(IROpcode::Add, ONE, ONE);
                  builder.createBranch(BYTE, left, right);
                  builder.setBlock(left);
                  builder.createJump(end);
                  builder.setBlock(right);
                  builder.createJump(end);
                  builder.setBlock(end);
                  builder.createReturn(sum);
              }),
              "");
}

TEST(VerifierTest, SaysWhereEachMistakeIs) {
    struct Case {
        std::string_view expected;
        std::function<void(IRFunction&, IRBuilder&)> build;
    };
    const std::vector<Case> cases{
        {"en el bloque 0, instrucción 0: no acaba en un salto ni en un retorno",
         [](IRFunction&, IRBuilder&) {}},
        {"en el bloque 0, instrucción 0: no acaba en un salto ni en un retorno",
         [](IRFunction&, IRBuilder& builder) { builder.createBinary(IROpcode::Add, ONE, ONE); }},
        {"en el bloque 0, instrucción 0: hay instrucciones detrás de un salto o de un retorno",
         [](IRFunction&, IRBuilder& builder) {
             builder.createReturn(ONE);
             builder.createReturn(ONE);
         }},
        {"en el bloque 0, instrucción 0: no tiene bloques",
         [](IRFunction& function, IRBuilder&) { function.blocks.clear(); }},
        {"en el bloque 0, instrucción 0: salta al bloque 7, que no existe",
         [](IRFunction&, IRBuilder& builder) { builder.createJump(7); }},
        {"en el bloque 0, instrucción 0: usa el valor %2 antes de asignarlo",
         [](IRFunction&, IRBuilder& builder) {
             builder.createBinary(IROpcode::Add, ONE, {.type = IRType::Int32, .id = 2});
             builder.createBinary(IROpcode::Add, ONE, ONE);
             builder.createReturn(ONE);
         }},
        {"en el bloque 0, instrucción 0: usa el valor %9 antes de asignarlo",
         [](IRFunction&, IRBuilder& builder) {
             builder.createReturn({.type = IRType::Int32, .id = 9});
         }},
        {"en el bloque 2, instrucción 0: usa el valor %1 antes de asignarlo",
         [](IRFunction&, IRBuilder& builder) {
             const auto middle = builder.createBlock();
             const auto end = builder.createBlock();
             builder.createBranch(BYTE, middle, end);
             builder.setBlock(middle);
             const IRValue sum = builder.createBinary(IROpcode::Add, ONE, ONE);
             builder.createJump(end);
             builder.setBlock(end);
             builder.createReturn(sum);
         }},
        {"en el bloque 0, instrucción 1: usa el valor %1 con otro tipo",
         [](IRFunction&, IRBuilder& builder) {
             builder.createAlloca(4, 4);
             builder.createReturn({.type = IRType::Int32, .id = 1});
         }},
        {"en el bloque 0, instrucción 1: asigna otra vez el valor %1",
         [](IRFunction& function, IRBuilder& builder) {
             builder.createBinary(IROpcode::Add, ONE, ONE);
             builder.createBinary(IROpcode::Add, ONE, ONE);
             last(function).result.id = 1;
             builder.createReturn(ONE);
         }},
        {"en el bloque 0, instrucción 0: no hay ningún valor %0",
         [](IRFunction& function, IRBuilder& builder) {
             builder.createBinary(IROpcode::Add, ONE, ONE);
             last(function).result.id = 0;
             builder.createReturn(ONE);
         }},
        {"en el bloque 0, instrucción 0: no hay ningún valor %9",
         [](IRFunction& function, IRBuilder& builder) {
             builder.createStore(ONE, ADDRESS);
             last(function).result.id = 9;
             builder.createReturn(ONE);
         }},
        {"en el bloque 0, instrucción 0: 300 no cabe en i8",
         [](IRFunction&, IRBuilder& builder) {
             builder.createBranch({.type = IRType::Int8, .constant = 300}, 0, 0);
         }},
    };
    for (const auto& [expected, build] : cases) {
        EXPECT_EQ(problemOf(build), "la IR de «f» está mal " + std::string(expected));
    }
}

TEST(VerifierTest, ChecksWhatEachOperationTakes) {
    const IRValue bigger{.type = IRType::Int64, .constant = 1};
    const IRValue nothing{};
    struct Case {
        std::string_view name;
        std::function<void(IRFunction&, IRBuilder&)> build;
    };
    const std::vector<Case> cases{
        {"alloca", [](IRFunction&, IRBuilder& builder) { builder.createAlloca(0, 1); }},
        {"alloca", [](IRFunction&, IRBuilder& builder) { builder.createAlloca(4, 3); }},
        {"load", [](IRFunction&, IRBuilder& builder) { builder.createLoad(IRType::Int8, ONE); }},
        {"load",
         [](IRFunction&, IRBuilder& builder) { builder.createLoad(IRType::Void, ADDRESS); }},
        {"store", [](IRFunction&, IRBuilder& builder) { builder.createStore(ONE, ONE); }},
        {"store", [&](IRFunction&, IRBuilder& builder) { builder.createStore(nothing, ADDRESS); }},
        {"add", [&](IRFunction&,
                    IRBuilder& builder) { builder.createBinary(IROpcode::Add, ONE, bigger); }},
        {"add", [](IRFunction&,
                   IRBuilder& builder) { builder.createBinary(IROpcode::Add, ADDRESS, ADDRESS); }},
        {"pointer-add",
         [](IRFunction&, IRBuilder& builder) {
             builder.createBinary(IROpcode::PointerAdd, ADDRESS, ONE);
         }},
        {"equal", [&](IRFunction&,
                      IRBuilder& builder) { builder.createBinary(IROpcode::Equal, ONE, bigger); }},
        {"truncate",
         [](IRFunction&, IRBuilder& builder) {
             builder.createConversion(IROpcode::Truncate, ONE, IRType::Int64);
         }},
        {"sign-extend",
         [](IRFunction&, IRBuilder& builder) {
             builder.createConversion(IROpcode::SignExtend, ONE, IRType::Int32);
         }},
        {"zero-extend",
         [](IRFunction&, IRBuilder& builder) {
             builder.createConversion(IROpcode::ZeroExtend, ONE, IRType::Pointer);
         }},
        {"branch", [](IRFunction&, IRBuilder& builder) { builder.createBranch(ONE, 0, 0); }},
        {"branch",
         [](IRFunction& function, IRBuilder& builder) {
             builder.createBranch(BYTE, 0, 0);
             last(function).targets.pop_back();
         }},
        {"return", [](IRFunction&, IRBuilder& builder) { builder.createReturn(); }},
        {"return", [&](IRFunction&, IRBuilder& builder) { builder.createReturn(bigger); }},
    };
    for (const auto& [name, build] : cases) {
        const std::string problem = problemOf([&build](IRFunction& function, IRBuilder& builder) {
            build(function, builder);
            if (!builder.isBlockFinished()) {
                builder.createReturn(ONE);
            }
        });
        EXPECT_EQ(problem, "la IR de «f» está mal en el bloque 0, instrucción 0: «" +
                               std::string(name) + "» no lleva esos operandos");
    }
}
