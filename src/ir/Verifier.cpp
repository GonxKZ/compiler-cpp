#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/Verifier.h>

#include <bit>
#include <cstddef>
#include <format>
#include <string_view>
#include <vector>

namespace cpp20::compiler::ir {

namespace {

class FunctionVerifier {
public:
    explicit FunctionVerifier(const IRFunction& function)
        : function_(function), types_(function.valueCount + std::size_t{1}, IRType::Void) {}

    void verify() {
        if (function_.blocks.empty()) {
            fail("no tiene bloques");
        }
        visit([this](const IRInstruction& instruction) { checkPlace(instruction); });
        visit([this](const IRInstruction& instruction) {
            checkShape(instruction);
            checkResult(instruction);
        });
        checkUses();
    }

private:
    // Calls a function with each instruction, and remembers where it is for the errors.
    template <typename Check>
    void visit(Check check) {
        for (block_ = 0; block_ < function_.blocks.size(); ++block_) {
            position_ = 0;
            const BasicBlock& block = function_.blocks[block_];
            if (block.instructions.empty()) {
                fail("no acaba en un salto ni en un retorno");
            }
            for (; position_ < block.instructions.size(); ++position_) {
                check(block.instructions[position_]);
            }
        }
        block_ = position_ = 0;
    }

    void checkPlace(const IRInstruction& instruction) const {
        const bool isLast = position_ + 1 == function_.blocks[block_].instructions.size();
        if (isLast && !isTerminator(instruction.opcode)) {
            fail("no acaba en un salto ni en un retorno");
        }
        if (!isLast && isTerminator(instruction.opcode)) {
            fail("hay instrucciones detrás de un salto o de un retorno");
        }
    }

    void checkShape(const IRInstruction& instruction) const {
        const std::vector<IRValue>& operands = instruction.operands;
        const IRType result = instruction.result.type;
        const auto type = [&](std::size_t operand) { return operands.at(operand).type; };
        const auto takes = [&](std::size_t count) { return operands.size() == count; };

        bool isRight = false;
        std::size_t targets = 0;
        switch (shapeOf(instruction.opcode)) {
            case IRShape::Alloca:
                isRight = takes(0) && result == IRType::Pointer && instruction.size > 0 &&
                          std::has_single_bit(instruction.alignment);
                break;
            case IRShape::Load:
                isRight = takes(1) && type(0) == IRType::Pointer && result != IRType::Void;
                break;
            case IRShape::Store:
                isRight = takes(2) && type(0) != IRType::Void && type(1) == IRType::Pointer &&
                          result == IRType::Void;
                break;
            case IRShape::Arithmetic:
                isRight = takes(2) && isInteger(result) && type(0) == result && type(1) == result;
                break;
            case IRShape::PointerAdd:
                isRight = takes(2) && type(0) == IRType::Pointer && type(1) == IRType::Int64 &&
                          result == IRType::Pointer;
                break;
            case IRShape::Comparison:
                isRight = takes(2) && type(0) != IRType::Void && type(0) == type(1) &&
                          result == IRType::Int8;
                break;
            // The integer types go from the smallest to the largest.
            case IRShape::Truncation:
                isRight = takes(1) && isInteger(type(0)) && isInteger(result) && result < type(0);
                break;
            case IRShape::Extension:
                isRight = takes(1) && isInteger(type(0)) && isInteger(result) && result > type(0);
                break;
            case IRShape::Jump:
                isRight = takes(0) && result == IRType::Void;
                targets = 1;
                break;
            case IRShape::Branch:
                isRight = takes(1) && type(0) == IRType::Int8 && result == IRType::Void;
                targets = 2;
                break;
            case IRShape::Return:
                isRight =
                    (function_.result == IRType::Void ? takes(0)
                                                      : takes(1) && type(0) == function_.result) &&
                    result == IRType::Void;
                break;
        }
        if (!isRight || instruction.targets.size() != targets) {
            fail(std::format("«{}» no lleva esos operandos", nameOf(instruction.opcode)));
        }
        for (const std::uint32_t target : instruction.targets) {
            if (target >= function_.blocks.size()) {
                fail(std::format("salta al bloque {}, que no existe", target));
            }
        }
    }

    void checkResult(const IRInstruction& instruction) {
        const IRValue& result = instruction.result;
        if (result == IRValue{}) {
            return;
        }
        if (result.type == IRType::Void || result.id == 0 || result.id >= types_.size()) {
            fail(std::format("no hay ningún valor %{}", result.id));
        }
        if (types_[result.id] != IRType::Void) {
            fail(std::format("asigna otra vez el valor %{}", result.id));
        }
        types_[result.id] = result.type;
    }

    void checkUses() {
        const std::vector<std::vector<bool>> knownAtStart = findKnownValues();
        std::vector<bool> known;
        visit([&](const IRInstruction& instruction) {
            if (position_ == 0) {
                known = knownAtStart[block_];
            }
            for (const IRValue& operand : instruction.operands) {
                if (operand.id == 0) {
                    if (operand != constantOf(operand.constant, operand.type)) {
                        fail(std::format("{} no cabe en {}", operand.constant,
                                         nameOf(operand.type)));
                    }
                } else if (operand.id >= types_.size() || !known[operand.id]) {
                    fail(std::format("usa el valor %{} antes de asignarlo", operand.id));
                } else if (operand.type != types_[operand.id]) {
                    fail(std::format("usa el valor %{} con otro tipo", operand.id));
                }
            }
            known[instruction.result.id] = true;
        });
    }

    // For each block, the values that are assigned when it starts, whatever path gets there.
    std::vector<std::vector<bool>> findKnownValues() const {
        // All of them, except where the function starts, and then takes out the ones that are
        // missing in some path until there is nothing else to take out.
        std::vector<std::vector<bool>> known(function_.blocks.size(),
                                             std::vector<bool>(types_.size(), true));
        known[0].assign(types_.size(), false);
        for (bool hasChanged = true; hasChanged;) {
            hasChanged = false;
            for (std::size_t block = 0; block < known.size(); ++block) {
                std::vector<bool> atEnd = known[block];
                for (const IRInstruction& instruction : function_.blocks[block].instructions) {
                    atEnd[instruction.result.id] = true;
                }
                for (const auto target : function_.blocks[block].instructions.back().targets) {
                    for (std::size_t id = 1; id < atEnd.size(); ++id) {
                        if (known[target][id] && !atEnd[id]) {
                            known[target][id] = false;
                            hasChanged = true;
                        }
                    }
                }
            }
        }
        return known;
    }

    [[noreturn]] void fail(std::string_view problem) const {
        throw utils::InternalError(
            std::format("la IR de «{}» está mal en el bloque {}, "
                        "instrucción {}: {}",
                        function_.name, block_, position_, problem));
    }

    const IRFunction& function_;
    std::vector<IRType> types_;  // of each value; Void until it is assigned
    std::size_t block_ = 0;
    std::size_t position_ = 0;
};

}  // namespace

void verify(const IRModule& module) {
    for (const IRFunction& function : module.functions) {
        FunctionVerifier(function).verify();
    }
}

}  // namespace cpp20::compiler::ir
