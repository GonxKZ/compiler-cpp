#include <compiler/common/utils/Utf8.h>
#include <gtest/gtest.h>

#include <string>
#include <utility>
#include <vector>

using namespace cpp20::compiler::utils;

// The first and the last of each length.
TEST(Utf8Test, DecodesTheFirstCharacter) {
    const std::vector<std::pair<std::string, char32_t>> cases{
        {{"\0", 1}, 0},
        {"\x7F", 0x7F},
        {"\xC2\x80", 0x80},
        {"\xDF\xBF", 0x7FF},
        {"\xE0\xA0\x80", 0x800},
        {"\xEF\xBF\xBF", 0xFFFF},
        {"\xED\x9F\xBF", 0xD7FF},
        {"\xEE\x80\x80", 0xE000},
        {"\xF0\x90\x80\x80", 0x10000},
        {"\xF4\x8F\xBF\xBF", 0x10FFFF},
    };
    for (const auto& [text, value] : cases) {
        const Utf8Character character = decodeUtf8(text + "\xBF");
        EXPECT_EQ(character.value, value);
        EXPECT_EQ(character.length, text.size()) << text;
    }
}

TEST(Utf8Test, RejectsWhatIsNotACharacter) {
    for (const std::string text : {
             "\x80",                  // the second byte of something
             "\xC3",                  // cut
             "\xC3\x28",              // the second byte is a letter
             "\xE2\x82\x28",          // the third one
             "\xF8\x88\x80\x80\x80",  // five bytes
             "\xFF",
             "\xC0\xAF",          // a slash with one byte too many
             "\xE0\x9F\xBF",      // the same with three bytes
             "\xF0\x8F\xBF\xBF",  // and with four
             "\xED\xA0\x80",      // half a character of UTF-16
             "\xF4\x90\x80\x80",  // over the last one
         }) {
        EXPECT_EQ(decodeUtf8(text).length, 0u) << testing::PrintToString(text);
    }
}
