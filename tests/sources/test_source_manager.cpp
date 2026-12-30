#include <compiler/common/diagnostics/SourceManager.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#ifndef _WIN32
#include <unistd.h>
#endif

using namespace cpp20::compiler::diagnostics;
using testing::HasSubstr;

namespace {

void write(const std::string& name, const std::string& text) {
    std::ofstream(name, std::ios::binary) << text;
}

std::string whyNot(const std::filesystem::path& path) {
    SourceManager sources;
    const SourceManager::LoadResult result = sources.load(path);
    EXPECT_EQ(result.file, 0u) << path;
    return result.problem;
}

}  // namespace

TEST(SourceManagerTest, KeepsTheTextAsItIsInTheFile) {
    const std::string text = "int main() {\r\n\treturn 42;\n}\r// \x01 \xFF";
    write("program.cpp", text);

    SourceManager sources;
    const auto [file, problem] = sources.load("program.cpp");
    ASSERT_NE(file, 0u) << problem;
    EXPECT_EQ(sources.text(file), text);
    EXPECT_EQ(sources.name(file), "program.cpp");
}

// Visual Studio writes it. It is not part of the program, and the columns do not count it.
TEST(SourceManagerTest, RemovesTheMarkOfUtf8) {
    write("mark.cpp", "\xEF\xBB\xBFint x;");

    SourceManager sources;
    const FileId file = sources.load("mark.cpp").file;
    EXPECT_EQ(sources.text(file), "int x;");
    EXPECT_EQ(sources.position({file, 4}).column, 5u);
}

TEST(SourceManagerTest, KnowsTheLineAndTheColumnOfEachByte) {
    SourceManager sources;
    const FileId file = sources.add("lines.cpp", "one\r\n\ttwo\rthree\n\nñ;");

    struct Case {
        std::uint32_t offset, line, column;
    };
    for (const Case& expected :
         std::vector<Case>{
             {0, 1, 1},    // o
             {3, 1, 4},    // the first of the two bytes that end the line
             {5, 2, 1},    // the tab
             {8, 2, 4},    // o, after a tab that counts as one
             {10, 3, 1},   // t, after a carriage return on its own
             {16, 4, 1},   // the empty line
             {17, 5, 1},   // the first byte of ñ
             {19, 5, 3},   // ;
             {20, 5, 4}})  // the end of the text, where whatever is missing at the end is
    {
        const LineColumn position = sources.position({file, expected.offset});
        EXPECT_EQ(position.line, expected.line) << expected.offset;
        EXPECT_EQ(position.column, expected.column) << expected.offset;
    }
}

TEST(SourceManagerTest, GivesTheLineOfAPlaceWithoutItsEnd) {
    SourceManager sources;
    const FileId file = sources.add("lines.cpp", "one\r\n\ttwo\rthree\n\nfive");

    EXPECT_EQ(sources.line({file, 0}), "one");
    EXPECT_EQ(sources.line({file, 4}), "one");
    EXPECT_EQ(sources.line({file, 7}), "\ttwo");
    EXPECT_EQ(sources.line({file, 12}), "three");
    EXPECT_EQ(sources.line({file, 16}), "");
    EXPECT_EQ(sources.line({file, 21}), "five");
}

TEST(SourceManagerTest, AnEmptyFileHasOneLine) {
    write("empty.cpp", "");

    SourceManager sources;
    const FileId file = sources.load("empty.cpp").file;
    ASSERT_NE(file, 0u);
    EXPECT_EQ(sources.position({file, 0}).line, 1u);
    EXPECT_EQ(sources.line({file, 0}), "");
}

TEST(SourceManagerTest, RejectsAFileOverTheLimit) {
    constexpr std::size_t MEGABYTE = std::size_t{1} << 20;
    write("fits.cpp", std::string(MEGABYTE, ' '));
    write("too-big.cpp", std::string(MEGABYTE + 1, ' '));

    SourceManager sources(MEGABYTE);
    EXPECT_NE(sources.load("fits.cpp").file, 0u);
    const auto [file, problem] = sources.load("too-big.cpp");
    EXPECT_EQ(file, 0u);
    EXPECT_EQ(problem, "pasa del límite de 1 MB");
}

TEST(SourceManagerTest, SaysWhyItCannotReadAFile) {
    std::filesystem::create_directory("folder");

    EXPECT_EQ(whyNot("missing.cpp"), "no existe");
    EXPECT_EQ(whyNot("no-folder/missing.cpp"), "no existe");
    EXPECT_EQ(whyNot("folder"), "es una carpeta");
}

#ifndef _WIN32
TEST(SourceManagerTest, SaysWhyItCannotReadALinkThatNamesItself) {
    std::filesystem::create_symlink("loop.cpp", "loop.cpp");
    EXPECT_EQ(whyNot("loop.cpp"), "hay un bucle de enlaces simbólicos");
}

TEST(SourceManagerTest, SaysThatItHasNoPermission) {
    if (geteuid() == 0) {
        GTEST_SKIP() << "root can read any file";
    }
    write("secret.cpp", "int x;");
    std::filesystem::permissions("secret.cpp", std::filesystem::perms::none);
    EXPECT_EQ(whyNot("secret.cpp"), "no hay permiso");
}

// What the shell passes for <(command). Its size is not known before reading it.
TEST(SourceManagerTest, ReadsAPipe) {
    int ends[2];
    ASSERT_EQ(pipe(ends), 0);
    const std::string text = "int x;\n";
    ASSERT_EQ(::write(ends[1], text.data(), text.size()), static_cast<ssize_t>(text.size()));
    close(ends[1]);

    SourceManager sources;
    const auto [file, problem] = sources.load("/dev/fd/" + std::to_string(ends[0]));
    close(ends[0]);
    ASSERT_NE(file, 0u) << problem;
    EXPECT_EQ(sources.text(file), text);
}

// It has no size either, and no end.
TEST(SourceManagerTest, StopsReadingAFileThatDoesNotEnd) {
    SourceManager sources(std::size_t{1} << 20);
    EXPECT_THAT(sources.load("/dev/zero").problem, HasSubstr("límite de 1 MB"));
}
#endif

// What the text of a file points to has to stay where it is when others arrive.
TEST(SourceManagerTest, AFileDoesNotMoveWhenOthersArrive) {
    SourceManager sources;
    const FileId first = sources.add("first.cpp", "x");
    const char* before = sources.text(first).data();
    for (int i = 0; i < 1000; ++i) {
        sources.add("other.cpp", "y");
    }
    EXPECT_EQ(sources.text(first).data(), before);
}

TEST(SourceManagerTest, SaysWhereAFileWasIncluded) {
    SourceManager sources;
    const FileId main = sources.add("main.cpp", "#include \"a.h\"\n");
    const FileId a = sources.add("a.h", "\n#include \"b.h\"\n", {main, 0});
    const FileId b = sources.add("b.h", "int x;", {a, 1});

    EXPECT_TRUE(sources.provenance({main, 0}).empty());
    const std::vector<ProvenanceNote> notes = sources.provenance({b, 4});
    ASSERT_EQ(notes.size(), 2u);
    EXPECT_EQ(notes[0].location, (SourceLocation{a, 1}));
    EXPECT_EQ(notes[1].location, (SourceLocation{main, 0}));
    EXPECT_EQ(notes[0].message, "incluido desde aquí");
}
