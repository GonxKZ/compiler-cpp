#include <compiler/ir/Dump.h>

#include <cstddef>
#include <format>
#include <ostream>
#include <string>

namespace cpp20::compiler::ir {

namespace {

std::string describe(const IRValue& value) {
    return value.id == 0 ? std::format("{}:{}", value.constant, nameOf(value.type))
                         : std::format("%{}:{}", value.id, nameOf(value.type));
}

std::string describe(const IRInstruction& instruction) {
    std::string text;
    if (instruction.result.type != IRType::Void) {
        text = describe(instruction.result) + " = ";
    }
    text += nameOf(instruction.opcode);
    if (instruction.opcode == IROpcode::Alloca) {
        text += std::format(" {} bytes, alignment {}", instruction.size, instruction.alignment);
    }
    std::string_view separator = " ";
    for (const IRValue& operand : instruction.operands) {
        text += std::format("{}{}", separator, describe(operand));
        separator = ", ";
    }
    for (const std::uint32_t target : instruction.targets) {
        text += std::format("{}block {}", separator, target);
        separator = ", ";
    }
    return text;
}

}  // namespace

void dump(const IRModule& module, std::ostream& output) {
    for (const IRFunction& function : module.functions) {
        output << std::format("function {} -> {}\n", function.name, nameOf(function.result));
        for (std::size_t block = 0; block < function.blocks.size(); ++block) {
            output << std::format("  block {}:\n", block);
            for (const IRInstruction& instruction : function.blocks[block].instructions) {
                output << "    " << describe(instruction) << '\n';
            }
        }
    }
}

}  // namespace cpp20::compiler::ir
