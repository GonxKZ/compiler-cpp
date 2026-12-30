#include <compiler/backend/coff/COFFWriter.h>
#include <compiler/common/utils/InternalError.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

using namespace cpp20::compiler::backend::coff;
using cpp20::compiler::utils::InternalError;

namespace {

// Reads an object from its bytes, with the positions of the specification and not with the
// structures that the writer uses.
class Reader {
public:
    explicit Reader(std::vector<std::uint8_t> bytes) : bytes_(std::move(bytes)) {}

    std::uint32_t number(std::size_t offset, int size) const {
        std::uint32_t result = 0;
        for (int i = size - 1; i >= 0; --i) {
            result = result << 8 | bytes_.at(offset + static_cast<std::size_t>(i));
        }
        return result;
    }

    // Up to the first 0
    std::string text(std::size_t offset, std::size_t limit) const {
        std::string result;
        while (result.size() < limit && bytes_.at(offset + result.size()) != 0) {
            result += static_cast<char>(bytes_.at(offset + result.size()));
        }
        return result;
    }

    std::size_t symbol(std::size_t index) const { return number(8, 4) + 18 * index; }
    std::string symbolName(std::size_t index) const {
        const std::size_t strings = symbol(number(12, 4));
        return number(symbol(index), 4) != 0
                   ? text(symbol(index), 8)
                   : text(strings + number(symbol(index) + 4, 4), bytes_.size());
    }

    std::size_t size() const { return bytes_.size(); }

private:
    std::vector<std::uint8_t> bytes_;
};

}  // namespace

TEST(COFFWriterTest, WritesTheHeaderOfAnObject) {
    const Reader object(writeCOFF({}));
    EXPECT_EQ(object.number(0, 2), 0x8664u);  // for x64
    EXPECT_EQ(object.number(2, 2), 0u);       // sections
    EXPECT_EQ(object.number(4, 4), 0u);       // date
    EXPECT_EQ(object.number(12, 4), 0u);      // symbols
    EXPECT_EQ(object.number(16, 2), 0u);      // size of the header that only programs have
    EXPECT_EQ(object.number(18, 2), 0u);      // characteristics
    EXPECT_EQ(object.number(20, 4), 4u);      // of the table of long names: its own size
    EXPECT_EQ(object.size(), 24u);
}

// 8 bytes is what a symbol has for its name.
TEST(COFFWriterTest, WritesNamesOfAnyLength) {
    COFFObject object;
    const std::vector<std::string> names{"main",
                                         "abcdefg",
                                         "abcdefgh",
                                         "abcdefghi",
                                         "f",
                                         std::string(200, 'x'),
                                         "__imp_ExitProcess"};
    for (const std::string& name : names) {
        COFFSymbol symbol;
        symbol.name = name;
        object.symbols.push_back(symbol);
    }
    const Reader bytes(writeCOFF(object));
    ASSERT_EQ(bytes.number(12, 4), names.size());
    for (std::size_t i = 0; i < names.size(); ++i) {
        EXPECT_EQ(bytes.symbolName(i), names[i]);
    }
    EXPECT_EQ(bytes.number(bytes.symbol(names.size()), 4), 4 + 10 + 201 + 18u);
}

TEST(COFFWriterTest, WritesEverySectionWithItsRelocations) {
    COFFObject object;
    object.sections.resize(3);
    object.sections[0].name = ".text";
    object.sections[0].characteristics = 0x60500020;
    object.sections[0].data = {1, 2, 3};
    object.sections[0].relocations = {{0x11223344, 5, 4}, {8, 1, 3}};
    object.sections[1].name = ".empty";
    object.sections[2].name = "8letters";
    object.sections[2].data = {9};
    object.symbols.push_back({.name = "f",
                              .value = 7,
                              .sectionNumber = 1,
                              .type = 0x20,
                              .storageClass = IMAGE_SYM_CLASS_STATIC});

    const Reader bytes(writeCOFF(object));
    EXPECT_EQ(bytes.number(2, 2), 3u);
    const std::size_t text = 20;
    EXPECT_EQ(bytes.text(text, 8), ".text");
    EXPECT_EQ(bytes.number(text + 8, 4), 0u);   // size in memory: only in a program
    EXPECT_EQ(bytes.number(text + 12, 4), 0u);  // address: the same
    EXPECT_EQ(bytes.number(text + 16, 4), 3u);  // size
    const std::size_t data = bytes.number(text + 20, 4);
    EXPECT_EQ(data, 20 + 3 * 40u);
    EXPECT_EQ(bytes.number(data, 3), 0x030201u);
    const std::size_t relocations = bytes.number(text + 24, 4);
    EXPECT_EQ(relocations, data + 3);
    EXPECT_EQ(bytes.number(text + 32, 2), 2u);
    EXPECT_EQ(bytes.number(text + 36, 4), 0x60500020u);
    EXPECT_EQ(bytes.number(relocations, 4), 0x11223344u);
    EXPECT_EQ(bytes.number(relocations + 4, 4), 5u);
    EXPECT_EQ(bytes.number(relocations + 8, 2), 4u);
    EXPECT_EQ(bytes.number(relocations + 10, 4), 8u);

    const std::size_t empty = text + 40;
    EXPECT_EQ(bytes.number(empty + 16, 4), 0u);
    EXPECT_EQ(bytes.number(empty + 20, 4), 0u);
    EXPECT_EQ(bytes.number(empty + 24, 4), 0u);
    const std::size_t last = empty + 40;
    EXPECT_EQ(bytes.text(last, 8), "8letters");
    EXPECT_EQ(bytes.number(last + 20, 4), relocations + 20);
    EXPECT_EQ(bytes.number(bytes.number(last + 20, 4), 1), 9u);

    const std::size_t symbol = bytes.symbol(0);
    EXPECT_EQ(symbol, relocations + 21);
    EXPECT_EQ(bytes.number(symbol + 8, 4), 7u);
    EXPECT_EQ(bytes.number(symbol + 12, 2), 1u);
    EXPECT_EQ(bytes.number(symbol + 14, 2), 0x20u);
    EXPECT_EQ(bytes.number(symbol + 16, 1), 3u);  // static
    EXPECT_EQ(bytes.number(symbol + 17, 1), 0u);  // other records after it
}

TEST(COFFWriterTest, RefusesWhatDoesNotFit) {
    COFFObject longName;
    longName.sections.resize(1);
    longName.sections[0].name = ".rdata$zzz";
    EXPECT_THROW(writeCOFF(longName), InternalError);

    COFFObject manyRelocations;
    manyRelocations.sections.resize(1);
    manyRelocations.sections[0].relocations.resize(65'536);
    EXPECT_THROW(writeCOFF(manyRelocations), InternalError);
    manyRelocations.sections[0].relocations.resize(65'535);
    EXPECT_NO_THROW(writeCOFF(manyRelocations));

    COFFObject manySections;
    manySections.sections.resize(65'536);
    EXPECT_THROW(writeCOFF(manySections), InternalError);
}
