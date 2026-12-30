#include <compiler/backend/codegen/CodeGenerator.h>
#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/Verifier.h>

#include <cstdint>
#include <format>
#include <utility>
#include <vector>

namespace cpp20::compiler::backend::codegen {

namespace {

class FunctionGenerator {
public:
    explicit FunctionGenerator(const ir::IRFunction& function) : function_(function) {}

    // It does not touch the stack, so it needs no prolog.
    MachineFunction generate() {
        for (const ir::BasicBlock& block : function_.blocks) {
            for (const ir::IRInstruction& instruction : block.instructions) {
                generate(instruction);
            }
        }
        MachineFunction result;
        result.name = function_.name;
        result.code = std::move(code_);
        return result;
    }

private:
    void generate(const ir::IRInstruction& instruction) {
        switch (instruction.opcode) {
            case ir::IROpcode::Return:
                if (!instruction.operands.empty()) {
                    loadResult(instruction.operands[0]);
                }
                emit(0xC3);  // ret
                return;
            default:
                throw utils::InternalError(
                    std::format("el generador no sabe traducir «{}», de la función «{}»",
                                nameOf(instruction.opcode), function_.name));
        }
    }

    // Puts a value where the caller looks for it. It is always a constant, because every
    // operation that gives another value has been refused before.
    void loadResult(const ir::IRValue& value) {
        const auto number = static_cast<std::uint64_t>(value.constant);
        if (value.type == ir::IRType::Int64 || value.type == ir::IRType::Pointer) {
            emit(0x48);  // mov rax, number
            emit(0xB8);
            emitNumber(number, 8);
        } else {
            emit(0xB8);  // mov eax, number
            emitNumber(number, 4);
        }
    }

    void emit(std::uint8_t byte) { code_.push_back(byte); }

    // From the lowest byte to the highest one
    void emitNumber(std::uint64_t number, int size) {
        for (int i = 0; i < size; ++i) {
            emit(static_cast<std::uint8_t>(number >> (8 * i)));
        }
    }

    const ir::IRFunction& function_;
    std::vector<std::uint8_t> code_;
};

}  // namespace

MachineModule generate(const ir::IRModule& module) {
    ir::verify(module);
    MachineModule result;
    for (const ir::IRFunction& function : module.functions) {
        result.functions.push_back(FunctionGenerator(function).generate());
    }
    return result;
}

}  // namespace cpp20::compiler::backend::codegen
