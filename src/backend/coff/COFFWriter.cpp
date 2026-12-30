#include <compiler/backend/coff/COFFWriter.h>
#include <compiler/common/utils/InternalError.h>

#include <bit>
#include <cstddef>
#include <cstring>
#include <format>
#include <limits>
#include <span>
#include <string>

namespace cpp20::compiler::backend::coff {

namespace {

static_assert(std::endian::native == std::endian::little,
              "the structures are copied as they are in memory");

template <typename Structure>
void append(std::vector<std::uint8_t>& bytes, const Structure& structure) {
    const auto* start = reinterpret_cast<const std::uint8_t*>(&structure);
    bytes.insert(bytes.end(), start, start + sizeof(Structure));
}

template <typename Field>
Field fit(std::size_t number) {
    if (number > std::numeric_limits<Field>::max()) {
        throw utils::InternalError(std::format("{} no cabe en un campo del objeto", number));
    }
    return static_cast<Field>(number);
}

std::size_t sizeOfRelocations(const COFFSection& section) {
    return section.relocations.size() * sizeof(IMAGE_RELOCATION);
}

// The data goes at that offset of the file, and the relocations after it.
IMAGE_SECTION_HEADER headerOf(const COFFSection& section, std::size_t offset) {
    IMAGE_SECTION_HEADER header{};
    if (section.name.size() > sizeof(header.Name)) {
        throw utils::InternalError("el nombre de una sección es demasiado largo: " + section.name);
    }
    std::memcpy(header.Name, section.name.data(), section.name.size());
    header.SizeOfRawData = fit<std::uint32_t>(section.data.size());
    if (!section.data.empty()) {
        header.PointerToRawData = fit<std::uint32_t>(offset);
    }
    if (!section.relocations.empty()) {
        header.PointerToRelocations = fit<std::uint32_t>(offset + section.data.size());
    }
    header.NumberOfRelocations = fit<std::uint16_t>(section.relocations.size());
    header.Characteristics = section.characteristics;
    return header;
}

// A name of more than 8 bytes goes with the other long ones, and here only where it is.
IMAGE_SYMBOL entryOf(const COFFSymbol& symbol, std::string& longNames) {
    IMAGE_SYMBOL entry{};
    if (symbol.name.size() <= sizeof(entry.N.ShortName)) {
        std::memcpy(entry.N.ShortName, symbol.name.data(), symbol.name.size());
    } else {
        // They start after their own size.
        entry.N.Name.Offset = fit<std::uint32_t>(sizeof(std::uint32_t) + longNames.size());
        longNames += symbol.name + '\0';
    }
    entry.Value = symbol.value;
    entry.SectionNumber = symbol.sectionNumber;
    entry.Type = symbol.type;
    entry.StorageClass = symbol.storageClass;
    return entry;
}

}  // namespace

std::vector<std::uint8_t> writeCOFF(const COFFObject& object) {
    const std::size_t dataOffset =
        sizeof(IMAGE_FILE_HEADER) + object.sections.size() * sizeof(IMAGE_SECTION_HEADER);

    std::vector<std::uint8_t> sectionHeaders;
    std::size_t offset = dataOffset;
    for (const COFFSection& section : object.sections) {
        append(sectionHeaders, headerOf(section, offset));
        offset += section.data.size() + sizeOfRelocations(section);
    }

    // Its Characteristics stay at 0: they are for programs, not for objects.
    IMAGE_FILE_HEADER header{};
    header.Machine = IMAGE_FILE_MACHINE_AMD64;
    header.NumberOfSections = fit<std::uint16_t>(object.sections.size());
    header.PointerToSymbolTable = fit<std::uint32_t>(offset);
    header.NumberOfSymbols = fit<std::uint32_t>(object.symbols.size());

    std::vector<std::uint8_t> bytes;
    append(bytes, header);
    bytes.insert(bytes.end(), sectionHeaders.begin(), sectionHeaders.end());
    for (const COFFSection& section : object.sections) {
        bytes.insert(bytes.end(), section.data.begin(), section.data.end());
        for (const IMAGE_RELOCATION& relocation : section.relocations) {
            append(bytes, relocation);
        }
    }

    std::string longNames;
    for (const COFFSymbol& symbol : object.symbols) {
        append(bytes, entryOf(symbol, longNames));
    }
    append(bytes, fit<std::uint32_t>(sizeof(std::uint32_t) + longNames.size()));
    bytes.insert(bytes.end(), longNames.begin(), longNames.end());
    return bytes;
}

}  // namespace cpp20::compiler::backend::coff
