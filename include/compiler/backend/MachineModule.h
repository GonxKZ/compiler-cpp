#pragma once

#include <cstdint>
#include <string>
#include <vector>

// What the code generator gives to the object writer: bytes for a Windows x64 processor, with
// everything that the linker and the system need to know about them.
namespace cpp20::compiler::backend {

// Bytes that only the linker can fill in, because it is the one that decides where the symbol
// goes. What is already in them is added to the result.
enum class RelocationKind : std::uint8_t {
    Rel32,     // 4 bytes: from the byte after them to the symbol
    Addr32NB,  // 4 bytes: from the start of the program in memory to the symbol
    Addr64,    // 8 bytes: the address of the symbol
};

struct Relocation {
    std::uint32_t offset = 0;  // from the start of the function or of the data
    RelocationKind kind = RelocationKind::Rel32;
    std::string symbol;
};

// Something that the prolog of a function does and Windows has to undo to leave the function
// from the middle, as in a stack trace or in an exception.
enum class UnwindKind : std::uint8_t {
    PushRegister,      // push register
    AllocateStack,     // sub rsp, value
    SetFrameRegister,  // lea register, [rsp + value]
    SaveRegister,      // mov [rsp + value], register
    SaveXmm,           // movaps [rsp + value], register
};

struct UnwindOperation {
    UnwindKind kind = UnwindKind::PushRegister;
    std::uint32_t offsetAfter = 0;  // from the start of the function to the next instruction
    std::uint8_t reg = 0;           // its number in the instructions: 3 is rbx, and also xmm3
    std::uint32_t value = 0;        // in bytes
};

struct MachineFunction {
    std::string name;
    std::vector<std::uint8_t> code;
    std::uint32_t alignment = 16;
    std::uint32_t prologSize = 0;
    std::vector<Relocation> relocations;
    std::vector<UnwindOperation> unwindOperations;  // in the order in which they run
    bool isExternal = true;                         // other objects can use it
    bool mayRepeat = false;  // several objects can have it, and the linker keeps one (COMDAT)
};

enum class DataSection : std::uint8_t {
    ReadOnly,       // .rdata
    Initialized,    // .data
    Uninitialized,  // .bss
};

struct DataObject {
    std::string name;
    DataSection section = DataSection::Initialized;
    std::vector<std::uint8_t> bytes;  // empty in .bss
    std::uint32_t zeroCount = 0;      // only in .bss: how many bytes it takes
    std::uint32_t alignment = 1;
    std::vector<Relocation> relocations;
    bool isExternal = true;
    bool mayRepeat = false;
};

struct MachineModule {
    std::vector<MachineFunction> functions;
    std::vector<DataObject> data;
    std::vector<std::string> externalSymbols;  // used here and defined in another object
};

}  // namespace cpp20::compiler::backend
