#include <compiler/common/utils/InternalError.h>
#include <compiler/ir/IR.h>

#include <array>
#include <cstddef>

namespace cpp20::compiler::ir {

namespace {

struct Opcode {
    std::string_view name;
    IRShape shape;
};

// In the order of IROpcode
constexpr std::array OPCODES = {
    Opcode{"alloca", IRShape::Alloca},
    Opcode{"load", IRShape::Load},
    Opcode{"store", IRShape::Store},
    Opcode{"add", IRShape::Arithmetic},
    Opcode{"subtract", IRShape::Arithmetic},
    Opcode{"multiply", IRShape::Arithmetic},
    Opcode{"signed-divide", IRShape::Arithmetic},
    Opcode{"unsigned-divide", IRShape::Arithmetic},
    Opcode{"signed-remainder", IRShape::Arithmetic},
    Opcode{"unsigned-remainder", IRShape::Arithmetic},
    Opcode{"and", IRShape::Arithmetic},
    Opcode{"or", IRShape::Arithmetic},
    Opcode{"xor", IRShape::Arithmetic},
    Opcode{"shift-left", IRShape::Arithmetic},
    Opcode{"signed-shift-right", IRShape::Arithmetic},
    Opcode{"unsigned-shift-right", IRShape::Arithmetic},
    Opcode{"pointer-add", IRShape::PointerAdd},
    Opcode{"equal", IRShape::Comparison},
    Opcode{"not-equal", IRShape::Comparison},
    Opcode{"signed-less", IRShape::Comparison},
    Opcode{"signed-less-or-equal", IRShape::Comparison},
    Opcode{"unsigned-less", IRShape::Comparison},
    Opcode{"unsigned-less-or-equal", IRShape::Comparison},
    Opcode{"truncate", IRShape::Truncation},
    Opcode{"sign-extend", IRShape::Extension},
    Opcode{"zero-extend", IRShape::Extension},
    Opcode{"jump", IRShape::Jump},
    Opcode{"branch", IRShape::Branch},
    Opcode{"return", IRShape::Return},
};
static_assert(OPCODES.size() == static_cast<std::size_t>(IROpcode::Return) + 1);

constexpr std::array<std::string_view, 6> TYPES = {"void", "i8", "i16", "i32", "i64", "ptr"};
static_assert(TYPES.size() == static_cast<std::size_t>(IRType::Pointer) + 1);

const Opcode& find(IROpcode opcode) {
    const auto index = static_cast<std::size_t>(opcode);
    if (index >= OPCODES.size()) {
        throw utils::InternalError("la IR no tiene esa operación");
    }
    return OPCODES[index];
}

}  // namespace

std::string_view nameOf(IRType type) {
    const auto index = static_cast<std::size_t>(type);
    if (index >= TYPES.size()) {
        throw utils::InternalError("la IR no tiene ese tipo");
    }
    return TYPES[index];
}

std::string_view nameOf(IROpcode opcode) { return find(opcode).name; }

IRShape shapeOf(IROpcode opcode) { return find(opcode).shape; }

bool isInteger(IRType type) { return type != IRType::Void && type != IRType::Pointer; }

bool isTerminator(IROpcode opcode) { return opcode >= IROpcode::Jump; }

IRValue constantOf(std::int64_t number, IRType type) {
    switch (type) {
        case IRType::Void:
            break;
        case IRType::Int8:
            return {.type = type, .constant = static_cast<std::int8_t>(number)};
        case IRType::Int16:
            return {.type = type, .constant = static_cast<std::int16_t>(number)};
        case IRType::Int32:
            return {.type = type, .constant = static_cast<std::int32_t>(number)};
        case IRType::Int64:
        case IRType::Pointer:
            return {.type = type, .constant = number};
    }
    throw utils::InternalError("una constante de la IR necesita un tipo con tamaño");
}

}  // namespace cpp20::compiler::ir
