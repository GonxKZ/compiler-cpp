#include <compiler/common/utils/InternalError.h>
#include <compiler/frontend/lexer/Literal.h>
#include <compiler/types/TypeContext.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "lexing.h"

using namespace cpp20::compiler::frontend;
using cpp20::compiler::types::TypeContext;
using testing::HasSubstr;

namespace {

// What a text that only has a literal is worth. The type goes in words.
struct Read {
    explicit Read(const std::string& text) {
        Lexed lexed(text);
        TypeContext types;
        const std::optional<LiteralValue> value =
            readLiteral(lexed.tokens, lexed.sources, types, lexed.diagnostics);
        errors = lexed.errors.str();
        EXPECT_NE(value.has_value(), lexed.diagnostics.hasErrors()) << text;
        if (value) {
            type = value->type->toString();
            integer = value->integer;
            bytes = value->bytes;
        }
    }

    std::string type;
    std::uint64_t integer = 0;
    std::string bytes;
    std::string errors;
};

}  // namespace

// [lex.icon], with the `long` of Windows, which has 32 bits.
TEST(LiteralTest, ANumberTakesTheFirstTypeWhereItFits) {
    struct Case {
        std::string text, type;
        std::uint64_t value;
    };
    for (const Case& expected : std::vector<Case>{
             {"0", "int", 0},
             {"42", "int", 42},
             {"2147483647", "int", 2147483647},
             {"2147483648", "long long", 2147483648},
             {"4294967296", "long long", 4294967296},
             {"9223372036854775807", "long long", 9223372036854775807},
             {"0x7FFFFFFF", "int", 0x7FFFFFFF},
             {"0x80000000", "unsigned int", 0x80000000},
             {"0xFFFFFFFF", "unsigned int", 0xFFFFFFFF},
             {"0x100000000", "long long", 0x100000000},
             {"0x8000000000000000", "unsigned long long", 0x8000000000000000},
             {"0xffffffffffffffff", "unsigned long long", 0xFFFFFFFFFFFFFFFF},
             {"0755", "int", 0755},
             {"00", "int", 0},
             {"037777777777", "unsigned int", 0xFFFFFFFF},
             {"0b1010", "int", 10},
             {"0B11", "int", 3},
             {"1'000'000", "int", 1000000},
             {"0x1'F", "int", 0x1F},
             {"0'17", "int", 15},
             {"1u", "unsigned int", 1},
             {"4294967296U", "unsigned long long", 4294967296},
             {"18446744073709551615u", "unsigned long long", 0xFFFFFFFFFFFFFFFF},
             {"1l", "long", 1},
             {"2147483648L", "long long", 2147483648},
             {"0x80000000L", "unsigned long", 0x80000000},
             {"1ul", "unsigned long", 1},
             {"1LU", "unsigned long", 1},
             {"4294967296ul", "unsigned long long", 4294967296},
             {"1ll", "long long", 1},
             {"1LL", "long long", 1},
             {"0x8000000000000000LL", "unsigned long long", 0x8000000000000000},
             {"1ull", "unsigned long long", 1},
             {"1llu", "unsigned long long", 1},
             {"1'0LLU", "unsigned long long", 10},
             {"4\\\n2", "int", 42},
         }) {
        const Read read(expected.text);
        EXPECT_EQ(read.type, expected.type) << expected.text;
        EXPECT_EQ(read.integer, expected.value) << expected.text;
        EXPECT_EQ(read.errors, "");
    }
}

TEST(LiteralTest, SaysWhatIsWrongInANumber) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {"0b1012", "1:6: error: la cifra «2» no existe en base 2 [E1006]"},
        {"0189", "1:3: error: la cifra «8» no existe en base 8 [E1006]"},
        {"0x", "1:3: error: faltan las cifras del número [E1006]"},
        {"0b", "1:3: error: faltan las cifras del número [E1006]"},
        {"0xg", "1:3: error: faltan las cifras del número [E1006]"},
        {"0x'1", "1:3: error: el separador «'» solo puede ir entre dos cifras [E1006]"},
        {"1'u", "1:2: error: el separador «'» solo puede ir entre dos cifras [E1006]"},
        {"12ab", "1:3: error: sufijo desconocido: «ab» [E1007]"},
        {"1lL", "1:2: error: sufijo desconocido: «lL» [E1007]"},
        {"1ulu", "1:2: error: sufijo desconocido: «ulu» [E1007]"},
        {"1lul", "1:2: error: sufijo desconocido: «lul» [E1007]"},
        {"1z", "1:2: error: sufijo desconocido: «z» [E1007]"},
        {"0b1.5", "1:4: error: sufijo desconocido: «.5» [E1007]"},
        {"9223372036854775808", "1:1: error: el número no cabe en ningún tipo entero [E1008]"},
        {"18446744073709551616u", "1:1: error: el número no cabe en ningún tipo entero [E1008]"},
        {"0x10000000000000000", "1:1: error: el número no cabe en ningún tipo entero [E1008]"},
        {"99999999999999999999999999", "1:1: error: el número no cabe en ningún tipo entero"},
        {"5_km", "1:1: error: característica no admitida: literales de usuario [E1002]"},
        {"1.5", "1:1: error: característica no admitida: coma flotante [E1002]"},
    };
    for (const auto& [text, expected] : cases) {
        EXPECT_THAT(Read(text).errors, HasSubstr("a.cpp:" + expected)) << text;
    }
}

// Every escape of [lex.ccon] but `\u`, which arrives with the preprocessor, and the ends of
// each class.
TEST(LiteralTest, ReadsTheEscapesOfACharacter) {
    const std::vector<std::pair<std::string, int>> cases{
        {R"('\n')", 10},
        {R"('\t')", 9},
        {R"('\r')", 13},
        {R"('\0')", 0},
        {R"('\a')", 7},
        {R"('\b')", 8},
        {R"('\f')", 12},
        {R"('\v')", 11},
        {R"('\\')", 92},
        {R"('\'')", 39},
        {R"('\"')", 34},
        {R"('\?')", 63},
        {R"('\x41')", 65},
        {R"('\101')", 65},
        {R"('a')", 97},
        {R"('"')", 34},
        {R"('\7')", 7},
        {R"('\x7F')", 127},
        {R"('\x000041')", 65},
        // `char` has a sign in Windows.
        {R"('\xff')", -1},
        {R"('\200')", -128},
    };
    for (const auto& [text, value] : cases) {
        const Read read(text);
        EXPECT_EQ(read.type, "char") << text;
        EXPECT_EQ(static_cast<std::int64_t>(read.integer), value) << text;
        EXPECT_EQ(read.errors, "");
    }
}

TEST(LiteralTest, ReadsStrings) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {R"("")", ""},
        {R"("hola")", "hola"},
        {R"("a\tb\n")", "a\tb\n"},
        {R"("\"'\'")", "\"''"},
        {R"("a\0b")", std::string("a\0b", 3)},
        {R"("\1012")", "A2"},  // three digits at most
        {"\"ñ\"", "ñ"},
        {"\"a\\\nb\"", "ab"},
        // Several in a row are one, and an escape does not go on in the next one.
        {R"("ab" "cd" /**/ "e")", "abcde"},
        {R"("\x4" "1")",
         "\x04"
         "1"},
    };
    for (const auto& [text, bytes] : cases) {
        const Read read(text);
        EXPECT_EQ(read.bytes, bytes + '\0') << text;
        EXPECT_EQ(read.type, "const char[" + std::to_string(bytes.size() + 1) + "]") << text;
        EXPECT_EQ(read.errors, "");
    }
}

TEST(LiteralTest, ReadsTheWordsThatAreLiterals) {
    EXPECT_EQ(Read("true").type, "bool");
    EXPECT_EQ(Read("true").integer, 1u);
    EXPECT_EQ(Read("false").type, "bool");
    EXPECT_EQ(Read("false").integer, 0u);
    EXPECT_EQ(Read("nullptr").type, "nullptr_t");
    EXPECT_EQ(Read("nullptr").integer, 0u);
}

TEST(LiteralTest, SaysWhatIsWrongInACharacterOrAString) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {"''", "1:1: error: falta el carácter entre las comillas [E1009]"},
        {"'ab'", "1:1: error: entre las comillas simples solo cabe un carácter de un byte [E1009]"},
        {"'ñ'", "1:1: error: entre las comillas simples solo cabe un carácter de un byte [E1009]"},
        {R"("a\qb")", R"(1:3: error: escape desconocido: «\q» [E1010])"},
        {R"("a\x")", R"(1:3: error: faltan las cifras del escape «\x» [E1010])"},
        {R"("\8")", R"(1:2: error: escape desconocido: «\8» [E1010])"},
        {R"('\400')", "1:2: error: el escape pasa de 255 y no cabe en un «char» [E1010]"},
        {R"("\x100")", "1:2: error: el escape pasa de 255 y no cabe en un «char» [E1010]"},
        {R"("\xFFFFFFFFFFFFFFFFFF41")", "1:2: error: el escape pasa de 255"},
        {R"("a" "\q")", R"(1:6: error: escape desconocido: «\q» [E1010])"},
        // The preprocessor's change reads these.
        {R"('\u0041')", R"(1:2: error: característica no admitida: escapes \u y \U [E1002])"},
        {R"("\U0001F600")", R"(1:2: error: característica no admitida: escapes \u y \U [E1002])"},
        {"R\"(a)\"", "1:1: error: característica no admitida: cadenas crudas [E1002]"},
        {"\"a\" LR\"(a)\"", "1:5: error: característica no admitida: cadenas crudas [E1002]"},
        // And these are of level 2, or never.
        {"L'a'", "1:1: error: característica no admitida: caracteres anchos [E1002]"},
        {"u8\"a\"", "1:1: error: característica no admitida: caracteres anchos [E1002]"},
        {"'a'_km", "1:1: error: característica no admitida: literales de usuario [E1002]"},
        {"\"a\"_km", "1:1: error: característica no admitida: literales de usuario [E1002]"},
    };
    for (const auto& [text, expected] : cases) {
        const Read read(text);
        EXPECT_THAT(read.errors, HasSubstr("a.cpp:" + expected)) << text;
        EXPECT_EQ(std::count(read.errors.begin(), read.errors.end(), '^'), 1) << read.errors;
    }
}

TEST(LiteralTest, DoesNotRepeatTheErrorOfTheLexer) {
    EXPECT_EQ(Read("\"a").errors,
              "a.cpp:1:1: error: cadena sin cerrar [E1004]\n"
              "\"a\n"
              "^\n");
}

// Its text is in the first line, where the definition of the macro would be.
TEST(LiteralTest, AnErrorInAMacroIsWhereTheProgramUsesIt) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {"0b12", "la cifra «2» no existe en base 2 [E1006]"},
        {"1.5", "característica no admitida: coma flotante [E1002]"},
        {R"('\u0041')", R"(característica no admitida: escapes \u y \U [E1002])"},
    };
    for (const auto& [text, expected] : cases) {
        Lexed lexed(text + "\n  X");
        lexed.tokens[0].usedAt = lexed.tokens[1].location;
        TypeContext types;
        readLiteral(std::span(lexed.tokens).first(1), lexed.sources, types, lexed.diagnostics);
        EXPECT_EQ(lexed.errors.str(), "a.cpp:2:3: error: " + expected + "\n  X\n  ^\n");
    }
}

TEST(LiteralTest, RefusesOtherTokens) {
    Lexed lexed("x");
    TypeContext types;
    EXPECT_THROW(readLiteral(lexed.tokens, lexed.sources, types, lexed.diagnostics),
                 cpp20::compiler::utils::InternalError);
}
