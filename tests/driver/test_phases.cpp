#include <compiler/driver/Phases.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <span>
#include <sstream>
#include <string>
#include <vector>

#include "run_driver.h"

using namespace cpp20::compiler;
using namespace cpp20::compiler::driver;

namespace {

std::vector<frontend::Token> allTokens(frontend::TokenSource& source) {
    std::vector<frontend::Token> tokens;
    for (frontend::Token token = source.next(); token.kind != frontend::TokenKind::EndOfFile;
         token = source.next()) {
        tokens.push_back(token);
    }
    return tokens;
}

}  // namespace

// When semantic analysis goes ahead of the code generator, that is not a mistake of the program
// or a bug of the compiler. The tree is made by hand because today nothing gives one like it.
TEST(PhasesTest, SaysThatItCannotTranslateAProgramYet) {
    CompilerOptions options;
    options.action = Action::Compile;
    options.output = "a.obj";
    std::ostringstream output;
    std::ostringstream errors;
    Session session(options, output, errors);
    const diagnostics::FileId file =
        session.sources.add("a.cpp", "const char* name()\n{\n    return \"uno\";\n}\n");
    const auto at = [file](std::uint32_t begin, std::uint32_t end) {
        return diagnostics::SourceRange{{file, begin}, {file, end}};
    };

    ast::TranslationUnit unit;
    const types::Type* character =
        session.types.qualified(session.types.builtin(types::TypeKind::Char), true, false);
    auto* text = unit.create<ast::Literal>(at(32, 37), std::span<const frontend::Token>());
    text->type = session.types.arrayOf(character, 4);
    text->bytes = "uno";
    auto* converted =
        unit.create<ast::ImplicitConversion>(text, session.types.builtin(types::TypeKind::Int));
    auto* statement = unit.create<ast::Return>(at(25, 38), converted);
    auto* body =
        unit.create<ast::Compound>(at(19, 40), unit.keep(std::vector<ast::Statement*>{statement}));
    unit.declarations.push_back(unit.create<ast::Function>(
        at(0, 40), "name", diagnostics::SourceLocation{file, 12},
        session.types.function(session.types.builtin(types::TypeKind::Int), {}, false), body));

    write("a.obj", "lo que hubiera");
    EXPECT_EQ(generate(unit, session), ExitCode::CannotFinish);
    EXPECT_EQ(errors.str(),
              "a.cpp:3:12: error: todavía no se genera código para valores de tipo «const "
              "char[4]» [E8001]\n"
              "    return \"uno\";\n"
              "           ^\n");
    EXPECT_EQ(output.str(), "");
    EXPECT_THAT(filesHere(), testing::ElementsAre("a.obj"));
    EXPECT_EQ(read("a.obj"), "lo que hubiera");
}

TEST(PhasesTest, TheParserAsksForTheTokensOneByOne) {
    std::ostringstream output;
    std::ostringstream errors;
    Session session({}, output, errors);
    const auto source = openUnit(session, session.sources.add("a.cpp", "int main"));
    EXPECT_EQ(allTokens(*source).size(), 2u);
    for (int i = 0; i < 3; ++i) {
        EXPECT_EQ(source->next().kind, frontend::TokenKind::EndOfFile);
    }
}

TEST(PhasesTest, AProgramWithErrorsHasNoTree) {
    for (const std::string text : {"int main() { return 1 }", "int main() { return nullptr; }"}) {
        std::ostringstream output;
        std::ostringstream errors;
        Session session({}, output, errors);
        const auto source = openUnit(session, session.sources.add("a.cpp", text));
        EXPECT_EQ(analyze(*source, session), nullptr) << text;
        EXPECT_EQ(session.diagnostics.errorCount(), 1u) << errors.str();
    }
}
