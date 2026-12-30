#include <compiler/frontend/lexer/Lexer.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "lexing.h"

using namespace cpp20::compiler::frontend;
namespace fs = std::filesystem;

namespace {

std::string read(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(input), {}};
}

// The tokens come in order, none is empty and they do not overlap.
void checkTokens(const std::string& text, const std::string& name) {
    const Lexed lexed(text);
    std::size_t end = 0;
    for (const Token& token : lexed.tokens) {
        ASSERT_GE(token.location.offset, end) << name;
        ASSERT_GT(token.length, 0u) << name;
        end = token.location.offset + token.length;
    }
    ASSERT_LE(end, text.size()) << name;
}

}  // namespace

TEST(BatteryTest, ReadsEveryProgram) {
    std::size_t programs = 0;
    for (const auto& entry : fs::recursive_directory_iterator(SOURCE_DIR "/tests/battery")) {
        if (entry.is_regular_file()) {
            ++programs;
            checkTokens(read(entry.path()), entry.path().string());
        }
    }
    EXPECT_EQ(programs, 42u);
}

// Cut at each byte, so that anything can be the last thing in the file.
TEST(BatteryTest, ReadsEveryPrefixOfEveryProgram) {
    for (const auto& entry : fs::recursive_directory_iterator(SOURCE_DIR "/tests/battery")) {
        if (!entry.is_regular_file()) {
            continue;
        }
        const std::string text = read(entry.path());
        for (std::size_t length = 0; length < text.size(); ++length) {
            checkTokens(text.substr(0, length), entry.path().string());
        }
    }
}

TEST(BatteryTest, ReadsEveryFileOfTheRepository) {
    std::size_t files = 0;
    for (const std::string folder : {"cmake", "docs", "examples", "include", "src", "tests"}) {
        for (const auto& entry : fs::recursive_directory_iterator(fs::path(SOURCE_DIR) / folder)) {
            if (entry.is_regular_file()) {
                ++files;
                checkTokens(read(entry.path()), entry.path().string());
            }
        }
    }
    EXPECT_GT(files, 100u);
}
