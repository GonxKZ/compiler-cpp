#include <compiler/ast/Dump.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/frontend/lexer/Lexer.h>
#include <compiler/frontend/parser/Parser.h>
#include <compiler/types/TypeContext.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace cpp20::compiler;
using frontend::TokenKind;
using testing::HasSubstr;

namespace {

struct Parsed {
    std::string tree;
    std::string errors;
};

// A preprocessor that only knows a macro: X, which stands for the first line of the file.
class SourceWithMacro final : public frontend::TokenSource {
public:
    SourceWithMacro(frontend::TokenSource& file, const diagnostics::SourceManager& sources) {
        std::vector<frontend::Token> body;
        frontend::Token token = file.next();
        do {
            body.push_back(token);
            token = file.next();
        } while (!token.startsLine);
        for (; token.kind != TokenKind::EndOfFile; token = file.next()) {
            if (spelling(token, sources) != "X") {
                tokens_.push_back(token);
                continue;
            }
            for (frontend::Token& copy : body) {
                copy.usedAt = token.location;
                tokens_.push_back(copy);
            }
        }
        tokens_.push_back(token);
    }

    frontend::Token next() override { return tokens_[std::min(next_++, tokens_.size() - 1)]; }

private:
    std::vector<frontend::Token> tokens_;  // the last one is EndOfFile
    std::size_t next_ = 0;
};

std::string errorsWithMacro(const std::string& text) {
    diagnostics::SourceManager sources;
    std::ostringstream errors;
    diagnostics::DiagnosticEngine engine(sources, errors);
    types::TypeContext types;
    frontend::Lexer lexer(sources.add("a.cpp", text), sources, engine);
    SourceWithMacro tokens(lexer, sources);
    frontend::parse(tokens, sources, types, engine);
    return errors.str();
}

Parsed parse(const std::string& text, std::size_t errorLimit = 20) {
    diagnostics::SourceManager sources;
    std::ostringstream errors;
    diagnostics::DiagnosticEngine engine(sources, errors, {.errorLimit = errorLimit});
    types::TypeContext types;
    frontend::Lexer lexer(sources.add("a.cpp", text), sources, engine);
    const auto unit = frontend::parse(lexer, sources, types, engine);

    std::ostringstream tree;
    ast::dump(*unit, sources, tree);
    return {tree.str(), errors.str()};
}

std::string repeat(const std::string& text, int times) {
    std::string all;
    for (int i = 0; i < times; ++i) {
        all += text;
    }
    return all;
}

std::string nestedBlocks(int levels) {
    return "int f() {" + repeat("{", levels) + "return 1;" + repeat("}", levels) + "}";
}

std::string nestedParentheses(int levels) {
    return "int f() { return " + repeat("(", levels) + "1" + repeat(")", levels) + "; }";
}

}  // namespace

TEST(ParserTest, MakesTheTreeOfTheFirstProgram) {
    const Parsed parsed = parse("int main() { return 42; }\n");
    EXPECT_EQ(parsed.errors, "");
    EXPECT_EQ(parsed.tree,
              "TranslationUnit\n"
              "  Function main «int ()» <a.cpp:1:1-1:26>\n"
              "    Compound <a.cpp:1:12-1:26>\n"
              "      Return <a.cpp:1:14-1:24>\n"
              "        Literal 42 <a.cpp:1:21-1:23>\n");
}

TEST(ParserTest, ReadsSeveralFunctionsAndNestedBlocks) {
    const Parsed parsed = parse("int f() {}\nint g() { { return ('a'); } }");
    EXPECT_EQ(parsed.errors, "");
    EXPECT_EQ(parsed.tree,
              "TranslationUnit\n"
              "  Function f «int ()» <a.cpp:1:1-1:11>\n"
              "    Compound <a.cpp:1:9-1:11>\n"
              "  Function g «int ()» <a.cpp:2:1-2:30>\n"
              "    Compound <a.cpp:2:9-2:30>\n"
              "      Compound <a.cpp:2:11-2:28>\n"
              "        Return <a.cpp:2:13-2:26>\n"
              "          Literal 'a' <a.cpp:2:21-2:24>\n");
}

TEST(ParserTest, AnEmptyFileIsAProgram) {
    for (const std::string text : {"", "\n", "// nothing\n", ";", "; ;"}) {
        const Parsed parsed = parse(text);
        EXPECT_EQ(parsed.errors, "") << text;
        EXPECT_EQ(parsed.tree, "TranslationUnit\n") << text;
    }
}

TEST(ParserTest, SeveralStringsAreOneLiteral) {
    EXPECT_THAT(parse("int f() { return \"a\" \"b\"\n\"c\"; }").tree,
                HasSubstr("Literal \"a\" \"b\" \"c\" <a.cpp:1:18-2:4>"));
}

TEST(ParserTest, SaysWhatItExpectedAndWhere) {
    // After what is there, because the next token can be many lines below.
    EXPECT_EQ(parse("int main() {\n    return 0\n\n}\n").errors,
              "a.cpp:2:13: error: se esperaba «;» [E2001]\n"
              "    return 0\n"
              "            ^\n");
    EXPECT_EQ(parse("int main( { return 0; }\n").errors,
              "a.cpp:1:11: error: se esperaba «)» [E2001]\n"
              "int main( { return 0; }\n"
              "          ^\n");
    EXPECT_EQ(parse("int main() return 0;\n").errors,
              "a.cpp:1:12: error: se esperaba «{» [E2001]\n"
              "int main() return 0;\n"
              "           ^\n");
    EXPECT_EQ(parse("int main() { return (1; }\n").errors,
              "a.cpp:1:23: error: se esperaba «)» [E2001]\n"
              "int main() { return (1; }\n"
              "                      ^\n");
    EXPECT_EQ(parse("int main() { return ); }\n").errors,
              "a.cpp:1:21: error: se esperaba una expresión [E2001]\n"
              "int main() { return ); }\n"
              "                    ^\n");
    EXPECT_EQ(parse("int main() { ) return 0; }\n").errors,
              "a.cpp:1:14: error: se esperaba una sentencia [E2001]\n"
              "int main() { ) return 0; }\n"
              "             ^\n");
    EXPECT_EQ(parse("int () { return 0; }\nint 3;\n").errors,
              "a.cpp:1:5: error: característica no admitida: punteros a función [E2002]\n"
              "int () { return 0; }\n"
              "    ^\n"
              "a.cpp:2:5: error: se esperaba un nombre [E2001]\n"
              "int 3;\n"
              "    ^\n");
    EXPECT_EQ(parse("esto no es C++\n").errors,
              "a.cpp:1:1: error: se esperaba una declaración [E2001]\n"
              "esto no es C++\n"
              "^\n");
    EXPECT_EQ(parse("int main() { return 0;\n").errors,
              "a.cpp:2:1: error: se esperaba «}» [E2001]\n"
              "\n"
              "^\n");
    EXPECT_EQ(parse("int main() { return 0; } }\n").errors,
              "a.cpp:1:26: error: sobra «}» [E2003]\n"
              "int main() { return 0; } }\n"
              "                         ^\n");
    EXPECT_EQ(parse("int").errors,
              "a.cpp:1:4: error: se esperaba un nombre [E2001]\n"
              "int\n"
              "   ^\n");
}

TEST(ParserTest, SeveralMistakesAreSeveralErrors) {
    EXPECT_EQ(parse("int f() { return ); return 1 }\n"
                    "int g() { return 2; }\n"
                    "int h( { }\n"
                    "int i() { return 3 return 4; }\n")
                  .errors,
              "a.cpp:1:18: error: se esperaba una expresión [E2001]\n"
              "int f() { return ); return 1 }\n"
              "                 ^\n"
              "a.cpp:1:29: error: se esperaba «;» [E2001]\n"
              "int f() { return ); return 1 }\n"
              "                            ^\n"
              "a.cpp:3:8: error: se esperaba «)» [E2001]\n"
              "int h( { }\n"
              "       ^\n"
              "a.cpp:4:19: error: se esperaba «;» [E2001]\n"
              "int i() { return 3 return 4; }\n"
              "                  ^\n");
}

TEST(ParserTest, AnErrorInAMacroIsWhereTheProgramUsesIt) {
    // Two uses are two mistakes, although the text is the same.
    EXPECT_EQ(errorsWithMacro(")\nint f() { return X; return X; }\n"),
              "a.cpp:2:18: error: se esperaba una expresión [E2001]\n"
              "int f() { return X; return X; }\n"
              "                 ^\n"
              "a.cpp:2:28: error: se esperaba una expresión [E2001]\n"
              "int f() { return X; return X; }\n"
              "                           ^\n");
    // The end of the number is not in this line.
    EXPECT_EQ(errorsWithMacro("1234567890\nint f() { return X }\n"),
              "a.cpp:2:18: error: se esperaba «;» [E2001]\n"
              "int f() { return X }\n"
              "                 ^\n");
}

// What is after the error is still read as it should.
TEST(ParserTest, OneMistakeIsOneError) {
    for (const std::string text : {
             "int f() { { { return 1; ",  // three `}` are missing in the same place
             "int f() { return \"a;\n}",  // the string takes the `;`
             "int f() { return 1\n return 2; }",
             "int f() { return (((1); }",
             "struct S { int x; int f() { return 1; } };\nint g() { return 1; }",
             "int f() { for (int i = 0; i < 3; ++i) { g({1}, 2); } return 1; }",
             "int f() { if (1) { } else if (2) return 1; else { } return 1; }",
             "int f() { try { } catch (int) { } catch (...) { } return 1; }",
             "int f() { g(1; }\nint h() { return 1; }",
             "int f(int a) { return a; }\nint g() { return 1; }",
             "int f(;\nint g() { return 1; }",
             "namespace n { int f() { return 1; } }\nint g() { return 1; }",
         }) {
        const std::string errors = parse(text).errors;
        std::size_t count = 0;
        for (std::size_t at = errors.find("error:"); at != std::string::npos;
             at = errors.find("error:", at + 1)) {
            ++count;
        }
        EXPECT_EQ(count, 1u) << text << '\n' << errors;
    }
}

TEST(ParserTest, NamesWhatItDoesNotSupport) {
    const std::vector<std::pair<std::string, std::string>> cases{
        // The names of docs/alcance.md
        {"template <typename T> T f(T a) { return a; }", "1:1|plantillas"},
        {"concept C = true;", "1:1|conceptos"},
        {"module x;", "1:1|módulos"},
        {"import <vector>;", "1:1|módulos"},
        {"export int f();", "1:1|módulos"},
        {"int f() { co_return 1; }", "1:11|corrutinas"},
        {"int f() { throw 1; }", "1:11|excepciones"},
        {"int f() noexcept { return 1; }", "1:9|excepciones"},
        {"int f() { try { } catch (...) { } }", "1:11|excepciones"},
        {"int f() { return typeid(int); }", "1:18|información de tipos"},
        {"class A { };", "1:1|clases con métodos"},
        {"int f() { return this; }", "1:18|clases con métodos"},
        {"union U { };", "1:1|uniones"},
        {"int f() { return [] { return 1; }(); }", "1:18|lambdas"},
        {"int f() { [] { }; }", "1:11|lambdas"},
        {"int f() { return new int; }", "1:18|new y delete"},
        {"int f() { delete p; }", "1:11|new y delete"},
        {"int operator+(S a, S b) { return 1; }", "1:5|sobrecarga de operadores"},
        {"int f() { return 1 <=> 2; }", "1:20|operador <=>"},
        {"int&& r = 1;", "1:4|referencias a temporales"},
        {"consteval int f() { return 1; }", "1:1|funciones constexpr"},
        {"constexpr const char* f() { return s; }", "1:1|funciones constexpr"},
        {"auto f() -> int { return 1; }", "1:1|auto"},
        {"int f() -> int { return 1; }", "1:9|retorno deducido"},
        {"decltype(1) x;", "1:1|decltype"},
        {"int (*f)(int);", "1:5|punteros a función"},
        {"int f() { goto a; }", "1:11|goto"},
        {"int f() { a: return 1; }", "1:11|goto"},
        {"alignas(8) int x;", "1:1|alineación a medida"},
        {"thread_local int x;", "1:1|variables de hilo"},
        {"asm(\"nop\");", "1:1|ensamblador en línea"},
        {"namespace n { }", "1:1|espacios de nombres"},
        {"int f() { std::g(); }", "1:11|espacios de nombres"},
        {"int f() { return ::x; }", "1:18|espacios de nombres"},
        {"int& r = x;", "1:4|referencias"},
        {"enum E { A };", "1:1|enumeraciones"},
        {"int f() { switch (1) { } }", "1:11|switch"},
        {"static_assert(true);", "1:1|static_assert"},
        {"constexpr int x = 1;", "1:1|variables constexpr"},
        {"auto x = 1;", "1:1|auto"},
        {"using T = int;", "1:1|alias de tipos"},
        {"typedef int T;", "1:1|alias de tipos"},
        {"wchar_t c;", "1:1|caracteres anchos"},
        {"[[nodiscard]] int f() { return 1; }", "1:1|atributos"},
        {"int f() { [[likely]] return 1; }", "1:11|atributos"},
        {"double f() { return 1; }", "1:1|coma flotante"},
        {"struct S { int x; };", "1:1|estructuras"},
        {"int x{1};", "1:6|iniciar con llaves"},
        {"int f() { return {1}; }", "1:18|iniciar con llaves"},
        {"inline int f() { return 1; }", "1:1|funciones inline"},
        // And others that are here until the parser knows all of level 1.
        {"long f() { return 1; }", "1:1|tipos distintos de int"},
        {"const int x = 1;", "1:1|tipos distintos de int"},
        {"int* p;", "1:4|tipos distintos de int"},
        {"int long x;", "1:5|tipos distintos de int"},
        {"static int f() { return 1; }", "1:1|static y extern"},
        {"extern \"C\" int f() { return 1; }", "1:1|static y extern"},
        {"int x;", "1:5|variables"},
        {"int x = 1;", "1:5|variables"},
        {"int x, y;", "1:5|variables"},
        {"int x[3];", "1:5|variables"},
        {"int f() { int x; }", "1:11|variables"},
        {"int f(int a) { return 1; }", "1:7|parámetros de función"},
        {"int f(void) { return 1; }", "1:7|parámetros de función"},
        {"int f(...) { return 1; }", "1:7|parámetros de función"},
        {"int f();", "1:5|prototipos de función"},
        {"int f() { if (1) return 1; }", "1:11|sentencias distintas de return"},
        {"int f() { 1; }", "1:11|sentencias distintas de return"},
        {"int f() { ; }", "1:11|sentencias distintas de return"},
        {"int f() { (1); }", "1:11|sentencias distintas de return"},
        {"int f() { g(); }", "1:11|sentencias distintas de return"},
        {"int f() { ++x; }", "1:11|sentencias distintas de return"},
        {"int f() { return x; }", "1:18|expresiones que no son un literal"},
        {"int f() { return -1; }", "1:18|expresiones que no son un literal"},
        {"int f() { return int(1); }", "1:18|expresiones que no son un literal"},
        {"int f() { return sizeof(int); }", "1:18|expresiones que no son un literal"},
        {"int f() { return 1 + 2; }", "1:20|expresiones que no son un literal"},
        {"int f() { return 1 ? 2 : 3; }", "1:20|expresiones que no son un literal"},
        {"int f() { return (1, 2); }", "1:20|expresiones que no son un literal"},
        {"int f() { return \"a\"[0]; }", "1:21|expresiones que no son un literal"},
    };
    for (const auto& [text, expected] : cases) {
        const std::size_t separator = expected.find('|');
        const std::string line =
            "a.cpp:" + expected.substr(0, separator) +
            ": error: característica no admitida: " + expected.substr(separator + 1) + " [E2002]\n";
        EXPECT_THAT(parse(text).errors, testing::StartsWith(line)) << text;
    }
}

TEST(ParserTest, AcceptsAsMuchNestingAsTheLimitAllows) {
    for (const auto program : {nestedBlocks, nestedParentheses}) {
        EXPECT_EQ(parse(program(frontend::MAX_NESTING)).errors, "");

        const std::string errors = parse(program(frontend::MAX_NESTING + 1)).errors;
        EXPECT_THAT(errors, HasSubstr("error: demasiados niveles, uno dentro de otro: el límite es "
                                      "256 [E2004]"));
        EXPECT_EQ(std::count(errors.begin(), errors.end(), '^'), 1) << errors;
        EXPECT_THAT(parse(program(100'000)).errors, HasSubstr("[E2004]"));
    }

    // Both kinds count together.
    EXPECT_THAT(parse("int f() {" + repeat("{", 200) + "return " + repeat("(", 57) + "1").errors,
                HasSubstr("[E2004]"));
}

// Whatever comes, it ends: a loop that does not read a token would stay here forever.
TEST(ParserTest, EndsWithAnyToken) {
    std::vector<std::string> texts;
    for (int kind = 0; kind <= static_cast<int>(TokenKind::While); ++kind) {
        std::string text = describe(static_cast<TokenKind>(kind));
        if (text.starts_with("«")) {
            text = text.substr(2, text.size() - 4);
        }
        texts.push_back(text);
    }
    texts.insert(texts.end(), {"x", "1", "1.5", "'a'", "\"a\"", "'", "@"});

    for (const std::string& a : texts) {
        for (const std::string& program :
             {a, a + a, "int " + a, "int f(" + a, "int f() " + a, "int f() { " + a + " ; }",
              "int f() { return " + a + " ; }", "int f() { return 1 " + a + " 2; }",
              "int f() { { " + a, a + " { ( ; } ) ; int f() { return 1; }"}) {
            const Parsed parsed = parse(program);
            EXPECT_TRUE(!parsed.errors.empty() ||
                        parsed.tree.find("Function") != std::string::npos ||
                        parsed.tree == "TranslationUnit\n")
                << program;
        }
    }
}
