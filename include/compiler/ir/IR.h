#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// The program between its tree and the machine code. A function is a list of blocks, and a
// block is a list of instructions that run one after another, up to a jump or a return.
//
// No value is assigned twice: each instruction gives a new one. The variables of the program,
// which do change, live in memory.
namespace cpp20::compiler::ir {

// How large a value is. Whether it has a sign is not here: each operation says it.
enum class IRType : std::uint8_t { Void, Int8, Int16, Int32, Int64, Pointer };

// `a > b` is `b < a`, `-a` is `0 - a` and `~a` is `a ^ -1`.
enum class IROpcode : std::uint8_t {
    // Memory
    Alloca,
    Load,
    Store,
    // Two numbers of the same type
    Add,
    Subtract,
    Multiply,
    SignedDivide,
    UnsignedDivide,
    SignedRemainder,
    UnsignedRemainder,
    And,
    Or,
    Xor,
    ShiftLeft,
    SignedShiftRight,
    UnsignedShiftRight,
    // An address, and how many bytes to move it
    PointerAdd,
    // The result is an Int8 that is 0 or 1.
    Equal,
    NotEqual,
    SignedLess,
    SignedLessOrEqual,
    UnsignedLess,
    UnsignedLessOrEqual,
    // To another size
    Truncate,
    SignExtend,
    ZeroExtend,
    // The end of a block
    Jump,
    Branch,
    Return,
};

// What an operation takes and gives.
enum class IRShape : std::uint8_t {
    Alloca,
    Load,
    Store,
    Arithmetic,
    PointerAdd,
    Comparison,
    Truncation,
    Extension,
    Jump,
    Branch,
    Return,
};

std::string_view nameOf(IRType type);
std::string_view nameOf(IROpcode opcode);
IRShape shapeOf(IROpcode opcode);
bool isInteger(IRType type);
// Whether a block ends in this operation.
bool isTerminator(IROpcode opcode);

// What an instruction uses: the result of another one of the same function, or a constant.
struct IRValue {
    IRType type = IRType::Void;
    std::uint32_t id = 0;  // of the instruction that gives it; 0 in a constant
    // As a number with sign, whatever it means for the program.
    std::int64_t constant = 0;

    bool operator==(const IRValue&) const = default;
};

// The constant with the bits of a number that fit in a type.
IRValue constantOf(std::int64_t number, IRType type);

struct IRInstruction {
    IROpcode opcode;
    IRValue result = {};  // of type Void if there is none
    std::vector<IRValue> operands = {};
    std::vector<std::uint32_t> targets = {};  // the blocks where it can go
    // What Alloca reserves, in bytes
    std::uint32_t size = 0;
    std::uint32_t alignment = 0;
};

struct BasicBlock {
    std::vector<IRInstruction> instructions;
};

struct IRFunction {
    std::string name;  // the one of the object
    IRType result = IRType::Void;
    std::vector<BasicBlock> blocks;  // the first one is where it starts
    std::uint32_t valueCount = 0;    // their ids go from 1 to this
};

struct IRModule {
    std::vector<IRFunction> functions;
};

}  // namespace cpp20::compiler::ir
