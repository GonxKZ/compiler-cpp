#include <compiler/ast/TranslationUnit.h>
#include <compiler/common/diagnostics/DiagnosticEngine.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/ir/Dump.h>
#include <compiler/ir/Verifier.h>
#include <compiler/lowering/Lowering.h>
#include <compiler/types/TypeContext.h>
#include <gtest/gtest.h>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace cpp20::compiler;
using types::TypeKind;

namespace {

// Trees made by hand, as semantic analysis leaves them. Everything is at the same place.
class LoweringTest : public testing::Test {
protected:
    ast::Literal* literal(std::uint64_t value, TypeKind type) {
        auto* expression = unit_.create<ast::Literal>(place_, std::span<const frontend::Token>());
        expression->type = types_.builtin(type);
        expression->integer = value;
        return expression;
    }

    ast::Return* returns(ast::Expression* value) {
        return unit_.create<ast::Return>(place_, value);
    }

    ast::Compound* block(const std::vector<ast::Statement*>& body) {
        return unit_.create<ast::Compound>(place_, unit_.keep(body));
    }

    void addFunction(std::string_view name, const types::Type* type, ast::Compound* body) {
        unit_.declarations.push_back(
            unit_.create<ast::Function>(place_, name, place_.begin, type, body));
    }

    const types::Type* functionThatReturns(TypeKind type) {
        return types_.function(types_.builtin(type), {}, false);
    }

    std::string lowered() {
        const std::optional<ir::IRModule> module = lowering::lower(unit_, engine_);
        if (!module) {
            return "";
        }
        EXPECT_NO_THROW(ir::verify(*module));
        std::ostringstream text;
        ir::dump(*module, text);
        return text.str();
    }

    diagnostics::SourceManager sources_;
    diagnostics::FileId file_ = sources_.add("a.cpp", "int f();\nx;\n");
    diagnostics::SourceRange place_{{file_, 9}, {file_, 10}};
    std::ostringstream errors_;
    diagnostics::DiagnosticEngine engine_{sources_, errors_};
    types::TypeContext types_;
    ast::TranslationUnit unit_;
};

}  // namespace

TEST_F(LoweringTest, TranslatesFunctionsThatReturnAConstant) {
    addFunction("f", functionThatReturns(TypeKind::Int),
                block({block({returns(literal(42, TypeKind::Int))})}));
    addFunction("g", functionThatReturns(TypeKind::LongLong),
                block({returns(literal(static_cast<std::uint64_t>(-1), TypeKind::LongLong))}));
    addFunction("h", functionThatReturns(TypeKind::Bool),
                block({returns(literal(1, TypeKind::Bool))}));
    EXPECT_EQ(lowered(),
              "function f -> i32\n"
              "  block 0:\n"
              "    return 42:i32\n"
              "function g -> i64\n"
              "  block 0:\n"
              "    return -1:i64\n"
              "function h -> i8\n"
              "  block 0:\n"
              "    return 1:i8\n");
}

TEST_F(LoweringTest, TheEndOfMainReturnsZero) {
    addFunction("main", functionThatReturns(TypeKind::Int), block({}));
    EXPECT_EQ(lowered(), "function main -> i32\n  block 0:\n    return 0:i32\n");
}

TEST_F(LoweringTest, NothingAfterAReturnRuns) {
    addFunction(
        "f", functionThatReturns(TypeKind::Int),
        block({block({returns(literal(1, TypeKind::Int)), returns(literal(2, TypeKind::Int))}),
               returns(literal(3, TypeKind::Int))}));
    EXPECT_EQ(lowered(), "function f -> i32\n  block 0:\n    return 1:i32\n");
}

TEST_F(LoweringTest, ConvertsAConstantAsTheTypesSay) {
    struct Case {
        std::uint64_t value;
        TypeKind from;
        TypeKind to;
        std::string_view expected;
    };
    constexpr auto MINUS_ONE = static_cast<std::uint64_t>(-1);
    for (const Case& test : {
             Case{97, TypeKind::Char, TypeKind::Int, "97:i32"},
             Case{MINUS_ONE, TypeKind::Char, TypeKind::Int, "-1:i32"},
             Case{4'294'967'295, TypeKind::UnsignedInt, TypeKind::Int, "-1:i32"},
             Case{4'294'967'295, TypeKind::UnsignedInt, TypeKind::LongLong, "4294967295:i64"},
             Case{MINUS_ONE, TypeKind::Int, TypeKind::UnsignedLongLong, "-1:i64"},
             Case{MINUS_ONE, TypeKind::UnsignedLongLong, TypeKind::LongLong, "-1:i64"},
             Case{0x1'0000'0001, TypeKind::LongLong, TypeKind::Int, "1:i32"},
             Case{0x1'0000'0000, TypeKind::LongLong, TypeKind::Bool, "1:i8"},
             Case{0, TypeKind::LongLong, TypeKind::Bool, "0:i8"},
             Case{1, TypeKind::Bool, TypeKind::Int, "1:i32"},
         }) {
        unit_.declarations.clear();
        auto* converted = unit_.create<ast::ImplicitConversion>(literal(test.value, test.from),
                                                                types_.builtin(test.to));
        addFunction("f", functionThatReturns(test.to), block({returns(converted)}));
        EXPECT_NE(lowered().find("    return " + std::string(test.expected) + "\n"),
                  std::string::npos)
            << test.expected;
    }
}

TEST_F(LoweringTest, SaysWhatItCannotTranslateYet) {
    const types::Type* integer = types_.builtin(TypeKind::Int);
    const types::Type* text =
        types_.pointerTo(types_.qualified(types_.builtin(TypeKind::Char), true, false));
    const types::Type* returnsInt = functionThatReturns(TypeKind::Int);

    ast::Literal* string = literal(0, TypeKind::Int);
    string->type = text;
    auto* unknownExpression = literal(0, TypeKind::Int);
    unknownExpression->kind = std::bit_cast<ast::ExpressionKind>(std::uint8_t{200});
    auto* unknownStatement = returns(literal(0, TypeKind::Int));
    unknownStatement->kind = std::bit_cast<ast::StatementKind>(std::uint8_t{200});

    const std::vector<std::pair<const types::Type*, ast::Compound*>> functions{
        {types_.function(text, {}, false), block({returns(string)})},
        {types_.function(types_.builtin(TypeKind::Void), {}, false), block({})},
        {types_.function(integer, {integer}, false), block({returns(literal(1, TypeKind::Int))})},
        {types_.function(integer, {}, true), block({returns(literal(1, TypeKind::Int))})},
        {returnsInt, block({returns(string)})},
        {returnsInt, block({returns(unknownExpression)})},
        {returnsInt,
         block({returns(unit_.create<ast::ImplicitConversion>(unknownExpression, integer))})},
        {returnsInt, block({unknownStatement})},
        {returnsInt, block({})},
    };
    const std::vector<std::string> expected{
        "funciones que devuelven «const char*»",
        "funciones que devuelven «void»",
        "funciones con parámetros",
        "funciones con parámetros",
        "valores de tipo «const char*»",
        "esta expresión",
        "esta expresión",
        "esta sentencia",
        "funciones que acaban sin return",
    };
    for (std::size_t i = 0; i < functions.size(); ++i) {
        unit_.declarations.clear();
        errors_.str("");
        addFunction("f", functions[i].first, functions[i].second);
        EXPECT_EQ(lowered(), "") << expected[i];
        EXPECT_EQ(errors_.str(), "a.cpp:2:1: error: todavía no se genera código para " +
                                     expected[i] + " [E8001]\nx;\n^\n");
    }

    unit_.declarations.clear();
    errors_.str("");
    addFunction("f", returnsInt, block({}));
    unit_.declarations[0]->kind = std::bit_cast<ast::DeclarationKind>(std::uint8_t{200});
    EXPECT_EQ(lowered(), "");
    EXPECT_NE(errors_.str().find("para esta declaración [E8001]"), std::string::npos);
}
