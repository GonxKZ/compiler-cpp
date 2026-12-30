#pragma once

#include <compiler/ir/IR.h>

#include <concepts>
#include <cstdint>

namespace cpp20::compiler::ir {

// Adds blocks and instructions to a function. The verifier is the one that checks them.
class IRBuilder {
public:
    explicit IRBuilder(IRFunction& function) : function_(function) {}

    // Adds an empty block and returns its number.
    std::uint32_t createBlock();
    // The next instructions go at the end of this block.
    void setBlock(std::uint32_t block);
    // Whether the block already ends in a jump or a return.
    bool isBlockFinished() const;

    template <std::integral Integer>
    static IRValue createImmediate(Integer number, IRType type) {
        return constantOf(static_cast<std::int64_t>(number), type);
    }

    // Reserves memory in the stack and returns its address.
    IRValue createAlloca(std::uint32_t size, std::uint32_t alignment);
    IRValue createLoad(IRType type, IRValue address);
    void createStore(IRValue value, IRValue address);
    // Any operation with two values: numbers, comparisons and PointerAdd.
    IRValue createBinary(IROpcode opcode, IRValue left, IRValue right);
    IRValue createConversion(IROpcode opcode, IRValue value, IRType type);
    void createJump(std::uint32_t target);
    void createBranch(IRValue condition, std::uint32_t ifTrue, std::uint32_t ifFalse);
    void createReturn();
    void createReturn(IRValue value);

private:
    // Its result, which is a new value.
    IRValue add(IRType type, IRInstruction instruction);
    void add(IRInstruction instruction);

    IRFunction& function_;
    std::uint32_t block_ = 0;
};

}  // namespace cpp20::compiler::ir
