#include <compiler/ast/Dump.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/common/utils/InternalError.h>
#include <compiler/frontend/lexer/Lexer.h>
#include <compiler/frontend/parser/Parser.h>
#include <compiler/semantic/SemanticAnalysis.h>
#include <compiler/types/TypeContext.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <bit>
#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace cpp20::compiler;
using testing::HasSubstr;

namespace {

struct Analyzed {
    explicit Analyzed(const std::string& text) {
        frontend::Lexer lexer(sources.add("a.cpp", text), sources, engine);
        unit = frontend::parse(lexer, sources, types, engine);
        EXPECT_EQ(output.str(), "") << text;
        semantic::analyze(*unit, sources, types, engine);
    }

    std::string errors() const { return output.str(); }
    std::string tree() const {
        std::ostringstream text;
        ast::dump(*unit, sources, text);
        return text.str();
    }

    diagnostics::SourceManager sources;
    std::ostringstream output;
    diagnostics::DiagnosticEngine engine{sources, output};
    types::TypeContext types;
    std::unique_ptr<ast::TranslationUnit> unit;
};

}  // namespace

TEST(SemanticAnalysisTest, GivesEachLiteralItsTypeAndItsValue) {
    const Analyzed analyzed("int main() { return 0x2A; }");
    EXPECT_EQ(analyzed.errors(), "");
    EXPECT_THAT(analyzed.tree(), HasSubstr("      Return <a.cpp:1:14-1:26>\n"
                                           "        Literal 42 «int» <a.cpp:1:21-1:25>\n"));
}

TEST(SemanticAnalysisTest, WritesEachConversionInTheTree) {
    const std::vector<std::pair<std::string, std::string>> cases{
        {"'a'", "Literal 97 «char»"}, {"'\\xFF'", "Literal -1 «char»"},
        {"true", "Literal 1 «bool»"}, {"7u", "Literal 7 «unsigned int»"},
        {"7L", "Literal 7 «long»"},   {"3000000000", "Literal 3000000000 «long long»"},
    };
    for (const auto& [text, literal] : cases) {
        const Analyzed analyzed("int f() { return " + text + "; }");
        EXPECT_EQ(analyzed.errors(), "");
        EXPECT_THAT(analyzed.tree(), HasSubstr("        ImplicitConversion «int» <"));
        EXPECT_THAT(analyzed.tree(), HasSubstr("          " + literal + " <")) << text;
    }
}

TEST(SemanticAnalysisTest, OnlyMainCanEndWithoutAReturn) {
    EXPECT_EQ(Analyzed("int main() { }").errors(), "");
    EXPECT_EQ(Analyzed("int main() { { } }").errors(), "");
    EXPECT_EQ(Analyzed("int f() { { return 1; } }").errors(), "");
    EXPECT_EQ(Analyzed("int f() { return 1; { } }").errors(), "");
    EXPECT_EQ(Analyzed("\nint f() { { } }\n").errors(),
              "a.cpp:2:5: error: característica no admitida: funciones sin return [E3002]\n"
              "int f() { { } }\n"
              "    ^\n");
}

TEST(SemanticAnalysisTest, ExplainsEachMistake) {
    EXPECT_EQ(
        Analyzed("int f() { return 1; }\nint g() { return 1; }\nint f() { return 2; }\n").errors(),
        "a.cpp:3:5: error: «f» ya está definida [E3003]\n"
        "int f() { return 2; }\n"
        "    ^\n"
        "a.cpp:1:5: nota: la primera definición es esta\n"
        "int f() { return 1; }\n"
        "    ^\n");
    EXPECT_EQ(Analyzed("int main() {\n    return \"uno\" \"dos\";\n}\n").errors(),
              "a.cpp:2:12: error: no se puede convertir «const char[7]» en «int» [E3004]\n"
              "    return \"uno\" \"dos\";\n"
              "           ^\n");
    EXPECT_EQ(Analyzed("int main() { return nullptr; }\n").errors(),
              "a.cpp:1:21: error: no se puede convertir «nullptr_t» en «int» [E3004]\n"
              "int main() { return nullptr; }\n"
              "                    ^\n");
    EXPECT_EQ(Analyzed("int main() { return; }\n").errors(),
              "a.cpp:1:14: error: «main» tiene que devolver un «int» [E3005]\n"
              "int main() { return; }\n"
              "             ^\n");
}

TEST(SemanticAnalysisTest, ReportsWhatIsWrongInALiteral) {
    EXPECT_EQ(Analyzed("int main() { return 09; }\n").errors(),
              "a.cpp:1:22: error: la cifra «9» no existe en base 8 [E1006]\n"
              "int main() { return 09; }\n"
              "                     ^\n");
    EXPECT_EQ(Analyzed("int main() { return 1.5; }\n").errors(),
              "a.cpp:1:21: error: característica no admitida: coma flotante [E1002]\n"
              "int main() { return 1.5; }\n"
              "                    ^\n");
}

// Whoever adds a node and forgets this analysis finds out here.
TEST(SemanticAnalysisTest, RefusesANodeThatItDoesNotKnow) {
    Analyzed analyzed("int f() { return 1; }");
    auto* function = static_cast<ast::Function*>(analyzed.unit->declarations[0]);
    function->body->body[0]->kind = std::bit_cast<ast::StatementKind>(std::uint8_t{200});
    EXPECT_THROW(
        semantic::analyze(*analyzed.unit, analyzed.sources, analyzed.types, analyzed.engine),
        utils::InternalError);
}
