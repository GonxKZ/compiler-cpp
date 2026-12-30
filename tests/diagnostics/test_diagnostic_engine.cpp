#include <compiler/common/diagnostics/Diagnostic.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <sstream>
#include <string>
#include <string_view>

using namespace cpp20::compiler::diagnostics;
using testing::HasSubstr;
using testing::Not;

namespace {

constexpr DiagnosticCode UNKNOWN_NAME{3001};
constexpr DiagnosticCode UNKNOWN_OPTION{9001};

// A source text, and what the engine writes about it.
class DiagnosticEngineTest : public testing::Test {
protected:
    // What is written for an error in the only `@` of the text, which is not part of it.
    std::string errorIn(std::string text) {
        const std::size_t offset = text.find('@');
        text.erase(offset, 1);
        const FileId file = sources_.add("prueba.cpp", text);
        DiagnosticEngine engine(sources_, output_);
        engine.error(UNKNOWN_NAME, {file, static_cast<std::uint32_t>(offset)}, "mal");
        return output_.str();
    }

    SourceManager sources_;
    std::ostringstream output_;
};

std::size_t count(std::string_view text, std::string_view part) {
    std::size_t times = 0;
    for (std::size_t at = text.find(part); at != std::string_view::npos;
         at = text.find(part, at + 1)) {
        ++times;
    }
    return times;
}

}  // namespace

// The example of docs/arquitectura.md, byte by byte.
TEST_F(DiagnosticEngineTest, WritesThePlaceTheCodeTheLineAndTheMark) {
    const FileId file = sources_.add("prueba.cpp", "int main()\n{\n    return y;\n}\n");
    DiagnosticEngine engine(sources_, output_);
    engine.error(UNKNOWN_NAME, {file, 24}, "«y» no está declarado");

    EXPECT_EQ(output_.str(),
              "prueba.cpp:3:12: error: «y» no está declarado [E3001]\n"
              "    return y;\n"
              "           ^\n");
}

TEST_F(DiagnosticEngineTest, TheMarkFollowsTabsAndLettersOfSeveralBytes) {
    EXPECT_EQ(errorIn("\t/* año */\t@y"),
              "prueba.cpp:1:13: error: mal [E3001]\n"
              "\t/* año */\ty\n"
              "\t         \t^\n");
}

TEST_F(DiagnosticEngineTest, MarksTheEndOfTheText) {
    EXPECT_EQ(errorIn("int x@"),
              "prueba.cpp:1:6: error: mal [E3001]\n"
              "int x\n"
              "     ^\n");
}

// A terminal obeys the first ones, and shows what is between the last two from right to left.
// The program can come from anybody.
TEST_F(DiagnosticEngineTest, DoesNotSendControlCharactersToTheTerminal) {
    EXPECT_EQ(errorIn("a\x1B[2Jb\x7F\xC2\x9B\xFF\xE2\x80\xAE@c\xE2\x80\xAC"),
              "prueba.cpp:1:14: error: mal [E3001]\n"
              "a<1B>[2Jb<7F><C2><9B><FF><E2><80><AE>c<E2><80><AC>\n"
              "                                     ^\n");
}

TEST_F(DiagnosticEngineTest, NeitherInTheMessageNorInTheNameOfTheFile) {
    const FileId file = sources_.add("a\x1B.cpp", "x\n");
    DiagnosticEngine engine(sources_, output_);
    engine.error(UNKNOWN_NAME, {file, 0}, "«\n\x07ñ»");
    EXPECT_THAT(output_.str(), testing::StartsWith("a<1B>.cpp:1:1: error: «<0A><07>ñ» [E3001]\n"));
}

TEST_F(DiagnosticEngineTest, ShowsAPartOfAVeryLongLine) {
    const std::string output =
        errorIn(std::string(100'000, 'a') + "@b" + std::string(100'000, 'c'));

    EXPECT_THAT(output, HasSubstr("prueba.cpp:1:100001: error"));
    EXPECT_LT(output.size(), 1000u);
    // The mark is still under the letter.
    std::istringstream lines(output);
    std::string header, source, mark;
    std::getline(lines, header);
    std::getline(lines, source);
    std::getline(lines, mark);
    EXPECT_EQ(source.at(mark.find('^')), 'b') << output;
}

// It does not start or end with half a letter either.
TEST_F(DiagnosticEngineTest, CutsALongLineBetweenCharacters) {
    std::string line;
    for (int i = 0; i < 200; ++i) {
        line += "ñ";
    }
    EXPECT_THAT(errorIn("a" + line + "@b" + line + "a"), Not(HasSubstr("<")));
}

TEST_F(DiagnosticEngineTest, AnErrorWithoutAPlaceNamesTheProgram) {
    DiagnosticEngine engine(sources_, output_);
    engine.error(UNKNOWN_OPTION, {}, "opción desconocida");
    EXPECT_EQ(output_.str(), "cpp20-compiler: error: opción desconocida [E9001]\n");
}

TEST_F(DiagnosticEngineTest, OnlyErrorsCountAsErrors) {
    const FileId file = sources_.add("a.cpp", "x\n");
    DiagnosticEngine engine(sources_, output_);
    engine.warning(UNKNOWN_NAME, {file, 0}, "cuidado");
    engine.note({file, 0}, "por esto");

    EXPECT_FALSE(engine.hasErrors());
    EXPECT_EQ(output_.str(),
              "a.cpp:1:1: aviso: cuidado [A3001]\nx\n^\n"
              "a.cpp:1:1: nota: por esto\nx\n^\n");
}

TEST_F(DiagnosticEngineTest, UsesOneTextForWhatIsNotSupported) {
    const FileId file = sources_.add("a.cpp", "goto\n");
    DiagnosticEngine engine(sources_, output_);
    engine.unsupported(DiagnosticCode{2002}, {file, 0}, "goto");
    EXPECT_THAT(output_.str(), HasSubstr("error: característica no admitida: goto [E2002]\n"));
    EXPECT_TRUE(engine.hasErrors());
}

TEST_F(DiagnosticEngineTest, HidesTheErrorsOverTheLimitAndSaysHowMany) {
    struct Case {
        std::size_t limit, shown;
        std::string last;
    };
    for (const Case& expected : {Case{0, 5, ""}, Case{1, 1, "4 (el límite es 1)"},
                                 Case{3, 3, "2 (el límite es 3)"}, Case{5, 5, ""}}) {
        std::ostringstream output;
        DiagnosticEngine engine(sources_, output, {.errorLimit = expected.limit});
        for (int i = 0; i < 5; ++i) {
            engine.error(UNKNOWN_OPTION, {}, "mal");
        }
        engine.finish();

        EXPECT_EQ(count(output.str(), "error: mal"), expected.shown) << expected.limit;
        EXPECT_EQ(engine.errorCount(), 5u);
        EXPECT_TRUE(engine.hasErrors());
        if (expected.last.empty()) {
            EXPECT_THAT(output.str(), Not(HasSubstr("límite")));
        } else {
            EXPECT_THAT(output.str(),
                        testing::EndsWith(
                            "cpp20-compiler: errores que no se enseñan: " + expected.last + "\n"));
        }
    }
}

TEST_F(DiagnosticEngineTest, ShowsTwentyErrorsUnlessToldOtherwise) {
    DiagnosticEngine engine(sources_, output_);
    for (int i = 0; i < 25; ++i) {
        engine.error(UNKNOWN_OPTION, {}, "mal");
    }
    EXPECT_EQ(count(output_.str(), "error: mal"), 20u);
}

TEST_F(DiagnosticEngineTest, HidesTheNotesOfAHiddenError) {
    DiagnosticEngine engine(sources_, output_, {.errorLimit = 1});
    engine.error(UNKNOWN_OPTION, {}, "uno");
    engine.note({}, "de uno");
    engine.error(UNKNOWN_OPTION, {}, "dos");
    engine.note({}, "de dos");
    engine.warning(UNKNOWN_OPTION, {}, "tres");
    engine.note({}, "de tres");

    EXPECT_THAT(output_.str(), HasSubstr("nota: de uno"));
    EXPECT_THAT(output_.str(), Not(HasSubstr("de dos")));
    EXPECT_THAT(output_.str(), HasSubstr("nota: de tres"));
}

TEST_F(DiagnosticEngineTest, AddsWhereTheFileWasIncluded) {
    const FileId main = sources_.add("main.cpp", "\n#include \"a.h\"\n");
    const FileId header = sources_.add("a.h", "y\n", {main, 1});
    DiagnosticEngine engine(sources_, output_);
    engine.error(UNKNOWN_NAME, {header, 0}, "mal");

    EXPECT_EQ(output_.str(),
              "a.h:1:1: error: mal [E3001]\n"
              "y\n"
              "^\n"
              "main.cpp:2:1: nota: incluido desde aquí\n"
              "#include \"a.h\"\n"
              "^\n");
}

TEST_F(DiagnosticEngineTest, UsesColorsOnlyWhenAsked) {
    const FileId file = sources_.add("a.cpp", "x\n");
    DiagnosticEngine plain(sources_, output_);
    plain.error(UNKNOWN_NAME, {file, 0}, "mal");
    EXPECT_THAT(output_.str(), Not(HasSubstr("\x1B")));

    std::ostringstream colored;
    DiagnosticEngine engine(sources_, colored, {.color = true});
    engine.error(UNKNOWN_NAME, {file, 0}, "mal");
    EXPECT_EQ(colored.str(),
              "a.cpp:1:1: \x1B[1;31merror:\x1B[0m mal [E3001]\n"
              "x\n"
              "\x1B[1;32m^\x1B[0m\n");
}
