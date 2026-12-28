#include <compiler/common/diagnostics/SourceManager.h>

#include <gtest/gtest.h>

#include <cstdint>
#include <fstream>

using namespace cpp20::compiler::diagnostics;

TEST(SourceFileTest, EndsEveryLineWithLineFeed) {
    const SourceFile file(1, "mixed.cpp", "one\r\ntwo\rthree\n\nfive");

    EXPECT_EQ(file.normalizedContent, "one\ntwo\nthree\n\nfive");
    ASSERT_EQ(file.lineCount(), 5u);
    EXPECT_EQ(file.getLine(2), "two");
    EXPECT_EQ(file.getLine(4), "");
    EXPECT_EQ(file.getLine(5), "five");
}

TEST(SourceFileTest, ConvertsOffsetsToLocationsAndBack) {
    const SourceFile file(7, "two_lines.cpp", "int x;\nint y;\n");

    const SourceLocation location = file.locationForOffset(11);
    EXPECT_EQ(location.line(), 2u);
    EXPECT_EQ(location.column(), 5u);
    EXPECT_EQ(location.fileId(), 7u);
    EXPECT_EQ(file.offsetForLocation(location), 11u);
}

TEST(SourceManagerTest, ReadsTheTextOfAFile) {
    std::ofstream("answer.cpp", std::ios::binary) << "int main() {\r\n    return 42;\r\n}\r\n";

    SourceManager sources;
    const std::uint32_t id = sources.loadFile("answer.cpp");
    ASSERT_NE(id, 0u);
    EXPECT_EQ(sources.getLine(SourceLocation(2, 1, 0, id)), "    return 42;");
}
