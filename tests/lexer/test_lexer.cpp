#include <compiler/frontend/lexer/Lexer.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "lexing.h"

using namespace cpp20::compiler::frontend;
using cpp20::compiler::diagnostics::LineColumn;
using cpp20::compiler::diagnostics::SourceLocation;
using testing::ElementsAre;
using testing::HasSubstr;
using testing::IsEmpty;

// [lex.pptoken]/3
TEST(LexerTest, TakesTheLongestPunctuator) {
    const std::vector<std::pair<std::string, std::vector<std::string>>> cases{
        {"a+++b", {"a", "++", "+", "b"}},
        {"a- -b", {"a", "-", "-", "b"}},
        {"x= =y", {"x", "=", "=", "y"}},
        {"a<<=b>>=c", {"a", "<<=", "b", ">>=", "c"}},
        {"a<=>b", {"a", "<=>", "b"}},
        {"p->*q", {"p", "->*", "q"}},
        {"....", {"...", "."}},
        {"..", {".", "."}},
        {"a%:%", {"a", "%:", "%"}},
        // The exception of [lex.pptoken]/3.2
        {"a<::b>", {"a", "<", "::", "b", ">"}},
        {"a<::", {"a", "<", "::"}},
        {"a<:::b", {"a", "<:", "::", "b"}},
        {"a<::>", {"a", "<:", ":>"}},
    };
    for (const auto& [text, expected] : cases) {
        EXPECT_EQ(Lexed(text).spellings(), expected) << text;
    }
}

TEST(LexerTest, KnowsWhereEachTokenIs) {
    const Lexed lexed("int alfa;\n\n   int beta;");
    ASSERT_EQ(lexed.tokens.size(), 6u);

    const auto position = [&lexed](std::size_t i) {
        const LineColumn at = lexed.sources.position(lexed.tokens[i].location);
        return std::pair(at.line, at.column);
    };
    EXPECT_EQ(position(0), std::pair(1u, 1u));
    EXPECT_EQ(position(1), std::pair(1u, 5u));
    EXPECT_EQ(position(2), std::pair(1u, 9u));
    EXPECT_EQ(position(4), std::pair(3u, 8u));
    for (const Token& token : lexed.tokens) {
        EXPECT_EQ(token.usedAt, token.location);
    }
}

TEST(LexerTest, KnowsWhatComesBeforeEachToken) {
    const Lexed lexed("a+b /**/c\n d/**/\n/**/e");
    struct Before {
        bool startsLine, followsSpace;
    };
    const std::vector<Before> expected{
        {true, false},   // a
        {false, false},  // +
        {false, false},  // b
        {false, true},   // c
        {true, true},    // d
        {true, true},    // e: a comment is a space, and it does not end a line
    };
    ASSERT_EQ(lexed.tokens.size(), expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i) {
        EXPECT_EQ(lexed.tokens[i].startsLine, expected[i].startsLine) << i;
        EXPECT_EQ(lexed.tokens[i].followsSpace, expected[i].followsSpace) << i;
    }
}

TEST(LexerTest, GivesTheEndAsManyTimesAsAsked) {
    Lexed lexed("a \n");
    Lexer lexer(lexed.file, lexed.sources, lexed.diagnostics);
    EXPECT_EQ(lexer.next().kind, TokenKind::Identifier);
    for (int i = 0; i < 3; ++i) {
        const Token end = lexer.next();
        EXPECT_EQ(end.kind, TokenKind::EndOfFile);
        EXPECT_EQ(end.location, (SourceLocation{lexed.file, 3}));
        EXPECT_EQ(end.length, 0u);
    }
}

TEST(LexerTest, SkipsComments) {
    const std::vector<std::pair<std::string, std::vector<std::string>>> cases{
        {"// one\nint x; // two\nint y; // three", {"int", "x", ";", "int", "y", ";"}},
        {"f(a,/*b*/c)", {"f", "(", "a", ",", "c", ")"}},
        {"a/* * / ** */b", {"a", "b"}},
        {"a/*/ b */c", {"a", "c"}},
        {"a/***/b", {"a", "b"}},
        {"a//*\nb//*/c", {"a", "b"}},
        {"a/ /b", {"a", "/", "/", "b"}},
        {"a//b\rc", {"a", "c"}},
        {"\"/*\" x \"//\"", {"\"/*\"", "x", "\"//\""}},
        // It goes on in the next line.
        {"a // b \\\nc\nd", {"a", "d"}},
    };
    for (const auto& [text, expected] : cases) {
        const Lexed lexed(text);
        EXPECT_EQ(lexed.spellings(), expected) << text;
        EXPECT_EQ(lexed.errors.str(), "");
    }
}

// [lex.phases]/1.2: a `\` at the end of a line joins it to the next one, wherever it is.
TEST(LexerTest, JoinsLines) {
    const std::vector<std::pair<std::string, std::vector<std::string>>> cases{
        {"in\\\nt x;", {"int", "x", ";"}},
        {"in\\\r\nt x;", {"int", "x", ";"}},
        {"in\\\rt x;", {"int", "x", ";"}},
        {"i\\\n\\\nnt", {"int"}},
        {"a+\\\n+b", {"a", "++", "b"}},
        {"<\\\n:\\\n:a", {"<", "::", "a"}},
        {"1\\\n2'\\\n3", {"12'3"}},
        {"\"a\\\nb\"", {"\"ab\""}},
        {"/\\\n/ a\nb", {"b"}},
        {"/\\\n* a *\\\n/b", {"b"}},
        {"\\\na\\\n", {"a"}},
        // This one is not at the end of its line.
        {"a\\ \nb", {"a", "b"}},
    };
    for (const auto& [text, expected] : cases) {
        EXPECT_EQ(Lexed(text).spellings(), expected) << text;
    }

    const Lexed lexed("in\\\nt x");
    EXPECT_EQ(lexed.tokens[0].kind, TokenKind::Int);
    EXPECT_TRUE(lexed.tokens[0].hasSplices);
    EXPECT_EQ(lexed.tokens[0].length, 5u);
    EXPECT_FALSE(lexed.tokens[1].hasSplices);
}

TEST(LexerTest, ANumberIsASingleToken) {
    const std::vector<std::string> integers{"0",    "42",   "0x1F",  "0XfFuLL",   "0b101", "0B1",
                                            "0755", "1u",   "1'000", "1'000'000", "0x1'F", "5_km",
                                            "1_e5", "12ab", "0x",    "0b1.5"};
    for (const std::string& text : integers) {
        EXPECT_THAT(Lexed(text + ";").spellings(), ElementsAre(text, ";"));
        EXPECT_EQ(Lexed(text).tokens[0].kind, TokenKind::IntegerLiteral) << text;
    }
    const std::vector<std::string> floating{"1.5",     ".5",     "2.",      "1e10",  "1e-5",
                                            "1E+5",    "1.5f",   "1'0.2'5", "1.2.3", "1e",
                                            "0x1.8p3", "0x1p-2", "0x.8p1"};
    for (const std::string& text : floating) {
        EXPECT_THAT(Lexed(text + ";").spellings(), ElementsAre(text, ";"));
        EXPECT_EQ(Lexed(text).tokens[0].kind, TokenKind::FloatingLiteral) << text;
    }
}

TEST(LexerTest, KnowsWhereANumberEnds) {
    EXPECT_THAT(Lexed("1 2").spellings(), ElementsAre("1", "2"));
    EXPECT_THAT(Lexed("1+2").spellings(), ElementsAre("1", "+", "2"));
    EXPECT_THAT(Lexed("0xe+1").spellings(), ElementsAre("0xe+1"));  // so does the standard
    EXPECT_THAT(Lexed("1...2").spellings(), ElementsAre("1...2"));
    EXPECT_THAT(Lexed("a.b").spellings(), ElementsAre("a", ".", "b"));
    EXPECT_THAT(Lexed("1'a'").spellings(), ElementsAre("1'a", "'"));
    EXPECT_THAT(Lexed("1''").spellings(), ElementsAre("1", "''"));
}

TEST(LexerTest, ALiteralIsASingleToken) {
    for (const std::string text :
         {"'a'", "'\\''", "'\\\\'", "L'a'", "u8'a'", "u'a'", "U'a'", "'a'_km", "'ab'", "''"}) {
        const Lexed lexed(text + ";");
        EXPECT_THAT(lexed.spellings(), ElementsAre(text, ";"));
        EXPECT_EQ(lexed.tokens[0].kind, TokenKind::CharacterLiteral) << text;
    }
    for (const std::string text : {R"("")",
                                   R"("a b")",
                                   R"("\"")",
                                   R"("a\\")",
                                   R"("/* a */ // b")",
                                   R"(L"a")",
                                   R"(u8"a")",
                                   R"(u"a")",
                                   R"(U"a")",
                                   R"("a"_km)",
                                   R"("que??/")",
                                   "\"ñ\"",
                                   "R\"(a\"b)\"",
                                   "R\"x()\")\")x\"",
                                   "R\"a\"b(x)a\"b\"",
                                   "R\"(a\\\nb)\"",
                                   "R\"(\n#a\n)\"",
                                   "LR\"(a)\"",
                                   "u8R\"(a)\"",
                                   "uR\"(a)\"",
                                   "UR\"(a)\"",
                                   "R\"(a)\"_km",
                                   "R\"0123456789abcdef(a)0123456789abcdef\""}) {
        const Lexed lexed(text + ";");
        EXPECT_THAT(lexed.spellings(), ElementsAre(text, ";"));
        EXPECT_EQ(lexed.tokens[0].kind, TokenKind::StringLiteral) << text;
        EXPECT_EQ(lexed.errors.str(), "");
    }

    EXPECT_THAT(Lexed("LL\"a\" R'a'").spellings(), ElementsAre("LL", "\"a\"", "R", "'a'"));
    EXPECT_THAT(Lexed("\"a\"\"b\"").spellings(), ElementsAre("\"a\"", "\"b\""));
}

TEST(LexerTest, SaysWhatIsNotClosed) {
    EXPECT_EQ(Lexed("int x = 'a;\nint y;").errors.str(),
              "a.cpp:1:9: error: carácter sin cerrar [E1004]\n"
              "int x = 'a;\n"
              "        ^\n");
    EXPECT_EQ(Lexed("f(L\"a\\\");\n").errors.str(),
              "a.cpp:1:3: error: cadena sin cerrar [E1004]\n"
              "f(L\"a\\\");\n"
              "  ^\n");
    EXPECT_EQ(Lexed("int x; /* a\n b *").errors.str(),
              "a.cpp:1:8: error: comentario sin cerrar [E1003]\n"
              "int x; /* a\n"
              "       ^\n");
    EXPECT_EQ(Lexed("f(R\"x(a)\";\n)\"").errors.str(),
              "a.cpp:1:3: error: cadena cruda sin cerrar [E1004]\n"
              "f(R\"x(a)\";\n"
              "  ^\n");
    EXPECT_THAT(Lexed("\"a\\").errors.str(), HasSubstr("a.cpp:1:1: error: cadena sin cerrar"));
}

// The error is in the line where the quote is missing, and the rest of the file is read.
TEST(LexerTest, GoesOnAfterALiteralThatIsNotClosed) {
    const Lexed lexed("a 'b;\nc");
    EXPECT_THAT(lexed.spellings(), ElementsAre("a", "'b;", "c"));
    EXPECT_TRUE(lexed.tokens[1].isMalformed);
    EXPECT_FALSE(lexed.tokens[2].isMalformed);
}

TEST(LexerTest, RejectsABadDelimiterOfARawString) {
    for (const std::string text :
         {"R\"a b(c)a b\"", "R\"\\(a)\\\"", "R\"0123456789abcdefg(a)0123456789abcdefg\"", "R\"a",
          "R\"a\"", "R\")a\"", "R\"a\n(b)\""}) {
        const Lexed lexed("x " + text + "\n;");
        EXPECT_THAT(lexed.errors.str(),
                    HasSubstr("a.cpp:1:4: error: una cadena cruda empieza con comillas"))
            << text;
        ASSERT_GE(lexed.tokens.size(), 2u);
        EXPECT_TRUE(lexed.tokens[1].isMalformed);
        EXPECT_EQ(lexed.tokens.back().kind, TokenKind::Semicolon);
    }
}

TEST(LexerTest, RejectsWhatIsNotPartOfCpp) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {"a@b", "1:2: error: carácter no admitido fuera de una cadena o un comentario: «@»"},
        {"a$b", "1:2: error: carácter no admitido fuera de una cadena o un comentario: «$»"},
        {"a\\b", "1:2: error: carácter no admitido fuera de una cadena o un comentario: «\\»"},
        {std::string("a\0b", 3),
         "1:2: error: carácter no admitido fuera de una cadena o un "
         "comentario: «<00>»"},
        {"a\x07"
         "b",
         "1:2: error: carácter no admitido fuera de una cadena o un comentario: «<07>»"},
    };
    for (const auto& [text, expected] : cases) {
        const Lexed lexed(text);
        EXPECT_THAT(lexed.errors.str(), HasSubstr(expected));
        EXPECT_THAT(lexed.spellings(), ElementsAre("a", "b"));
    }
}

// Otherwise `año` would be two names and one error more for each letter.
TEST(LexerTest, AWordWithOtherLettersIsASingleError) {
    const Lexed lexed("int año_ñu = 1;");
    EXPECT_EQ(lexed.errors.str(),
              "a.cpp:1:6: error: carácter no admitido fuera de una cadena o un comentario: «ñ» "
              "[E1001]\n"
              "int año_ñu = 1;\n"
              "     ^\n");
    EXPECT_THAT(lexed.spellings(), ElementsAre("int", "año_ñu", "=", "1", ";"));
    EXPECT_TRUE(lexed.tokens[1].isMalformed);

    EXPECT_THAT(Lexed("\xFF\xFE"
                      "a")
                    .errors.str(),
                HasSubstr("«<FF>»"));
}

// The preprocessor arrives in another change. Until then, no directive can pass in silence.
TEST(LexerTest, RejectsDirectives) {
    const Lexed lexed("  #define A \"b' /*\n*/ c\nint x;\n# \\\n if 1\n%:endif");
    EXPECT_EQ(lexed.errors.str(),
              "a.cpp:1:3: error: característica no admitida: directivas del preprocesador "
              "[E1002]\n"
              "  #define A \"b' /*\n"
              "  ^\n"
              "a.cpp:4:1: error: característica no admitida: directivas del preprocesador "
              "[E1002]\n"
              "# \\\n"
              "^\n"
              "a.cpp:6:1: error: característica no admitida: directivas del preprocesador "
              "[E1002]\n"
              "%:endif\n"
              "^\n");
    EXPECT_THAT(lexed.spellings(), ElementsAre("int", "x", ";"));

    EXPECT_THAT(Lexed("a # b").errors.str(), IsEmpty());
}
