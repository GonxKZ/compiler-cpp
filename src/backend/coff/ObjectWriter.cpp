#include <compiler/backend/coff/COFFWriter.h>
#include <compiler/backend/coff/ObjectWriter.h>
#include <compiler/backend/unwind/UnwindTables.h>
#include <compiler/common/utils/InternalError.h>

#include <algorithm>
#include <bit>
#include <cstddef>
#include <format>
#include <string>
#include <unordered_map>
#include <utility>

namespace cpp20::compiler::backend::coff {

namespace {

constexpr std::uint16_t FUNCTION = 0x20;  // the only type of symbol that the linkers look at

// The instruction that stops a program (int3). It fills the space between two functions, so
// that running past the end of one is noticed at once.
constexpr std::uint8_t FILLER = 0xCC;

std::uint32_t alignmentFlag(std::uint32_t alignment) {
    if (!std::has_single_bit(alignment) || alignment > 8192) {
        throw utils::InternalError(
            std::format("una sección no se puede alinear a {} bytes", alignment));
    }
    return (static_cast<std::uint32_t>(std::countr_zero(alignment)) + 1) << 20;
}

std::uint16_t typeOf(RelocationKind kind) {
    switch (kind) {
        case RelocationKind::Rel32:
            return IMAGE_REL_AMD64_REL32;
        case RelocationKind::Addr32NB:
            return IMAGE_REL_AMD64_ADDR32NB;
        case RelocationKind::Addr64:
            return IMAGE_REL_AMD64_ADDR64;
    }
    throw utils::InternalError("el escritor de objetos no conoce esa relocalización");
}

class ObjectBuilder {
public:
    COFFObject build(const MachineModule& module) {
        if (!module.data.empty()) {
            throw utils::InternalError("el escritor de objetos todavía no sabe escribir datos");
        }

        COFFSection text;
        text.name = ".text";
        std::uint32_t alignment = alignmentFlag(1);
        for (const MachineFunction& function : module.functions) {
            check(function);
            alignment = std::max(alignment, alignmentFlag(function.alignment));
            while (text.data.size() % function.alignment != 0) {
                text.data.push_back(FILLER);
            }
            addSymbol({.name = function.name,
                       .value = static_cast<std::uint32_t>(text.data.size()),
                       .sectionNumber = 1,
                       .type = FUNCTION,
                       .storageClass = function.isExternal ? IMAGE_SYM_CLASS_EXTERNAL
                                                           : IMAGE_SYM_CLASS_STATIC});
            text.data.insert(text.data.end(), function.code.begin(), function.code.end());
        }
        text.characteristics =
            IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ | alignment;
        for (const std::string& name : module.externalSymbols) {
            addSymbol({.name = name});
        }

        // When all the symbols have their number, because a function can use a later one.
        for (std::size_t i = 0; i < module.functions.size(); ++i) {
            for (const Relocation& relocation : module.functions[i].relocations) {
                text.relocations.push_back({object_.symbols[i].value + relocation.offset,
                                            numberOf(relocation.symbol), typeOf(relocation.kind)});
            }
        }
        object_.sections.push_back(std::move(text));
        return std::move(object_);
    }

private:
    static void check(const MachineFunction& function) {
        if (function.mayRepeat || unwind::needsTable(function)) {
            throw utils::InternalError(std::format(
                "el escritor de objetos todavía no sabe escribir «{}», que {}", function.name,
                function.mayRepeat ? "puede repetirse en otros objetos"
                                   : "necesita una tabla de desenrollado"));
        }
    }

    void addSymbol(COFFSymbol symbol) {
        const auto number = static_cast<std::uint32_t>(object_.symbols.size());
        if (!numbers_.try_emplace(symbol.name, number).second) {
            throw utils::InternalError(std::format("dos símbolos se llaman «{}»", symbol.name));
        }
        object_.symbols.push_back(std::move(symbol));
    }

    std::uint32_t numberOf(const std::string& name) const {
        const auto found = numbers_.find(name);
        if (found == numbers_.end()) {
            throw utils::InternalError(std::format("nadie define el símbolo «{}»", name));
        }
        return found->second;
    }

    COFFObject object_;
    std::unordered_map<std::string, std::uint32_t> numbers_;  // of each symbol, by its name
};

}  // namespace

std::vector<std::uint8_t> writeObject(const MachineModule& module) {
    return writeCOFF(ObjectBuilder().build(module));
}

}  // namespace cpp20::compiler::backend::coff
