#include <compiler/ir/IRBuilder.h>

#include <utility>

namespace cpp20::compiler::ir {

std::uint32_t IRBuilder::createBlock() {
    function_.blocks.emplace_back();
    return static_cast<std::uint32_t>(function_.blocks.size() - 1);
}

void IRBuilder::setBlock(std::uint32_t block) { block_ = block; }

bool IRBuilder::isBlockFinished() const {
    const auto& instructions = function_.blocks.at(block_).instructions;
    return !instructions.empty() && isTerminator(instructions.back().opcode);
}

IRValue IRBuilder::createAlloca(std::uint32_t size, std::uint32_t alignment) {
    return add(IRType::Pointer, {.opcode = IROpcode::Alloca, .size = size, .alignment = alignment});
}

IRValue IRBuilder::createLoad(IRType type, IRValue address) {
    return add(type, {.opcode = IROpcode::Load, .operands = {address}});
}

void IRBuilder::createStore(IRValue value, IRValue address) {
    add({.opcode = IROpcode::Store, .operands = {value, address}});
}

IRValue IRBuilder::createBinary(IROpcode opcode, IRValue left, IRValue right) {
    const IRType type = shapeOf(opcode) == IRShape::Comparison ? IRType::Int8 : left.type;
    return add(type, {.opcode = opcode, .operands = {left, right}});
}

IRValue IRBuilder::createConversion(IROpcode opcode, IRValue value, IRType type) {
    return add(type, {.opcode = opcode, .operands = {value}});
}

void IRBuilder::createJump(std::uint32_t target) {
    add({.opcode = IROpcode::Jump, .targets = {target}});
}

void IRBuilder::createBranch(IRValue condition, std::uint32_t ifTrue, std::uint32_t ifFalse) {
    add({.opcode = IROpcode::Branch, .operands = {condition}, .targets = {ifTrue, ifFalse}});
}

void IRBuilder::createReturn() { add({.opcode = IROpcode::Return}); }

void IRBuilder::createReturn(IRValue value) {
    add({.opcode = IROpcode::Return, .operands = {value}});
}

IRValue IRBuilder::add(IRType type, IRInstruction instruction) {
    instruction.result = {.type = type, .id = ++function_.valueCount};
    const IRValue result = instruction.result;
    add(std::move(instruction));
    return result;
}

void IRBuilder::add(IRInstruction instruction) {
    function_.blocks.at(block_).instructions.push_back(std::move(instruction));
}

}  // namespace cpp20::compiler::ir
