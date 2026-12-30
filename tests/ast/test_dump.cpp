#include <compiler/ast/Dump.h>
#include <compiler/common/diagnostics/SourceManager.h>
#include <compiler/common/utils/InternalError.h>
#include <compiler/types/TypeContext.h>
#include <gtest/gtest.h>

#include <bit>
#include <cstdint>
#include <sstream>
#include <vector>

using namespace cpp20::compiler::ast;
using namespace cpp20::compiler::diagnostics;
using cpp20::compiler::frontend::Token;
using cpp20::compiler::frontend::TokenKind;
using cpp20::compiler::types::TypeContext;
using cpp20::compiler::types::TypeKind;

namespace {

class DumpTest : public testing::Test {
protected:
    SourceRange range(std::uint32_t begin, std::uint32_t end) const {
        return {{file_, begin}, {file_, end}};
    }

    Literal* literal(TokenKind kind, std::uint32_t begin, std::uint32_t end) {
        const Token token{.kind = kind, .length = end - begin, .location = {file_, begin}};
        return unit_.create<Literal>(range(begin, end), unit_.keep(std::vector{token}));
    }

    void addFunction(const std::vector<Statement*>& body) {
        const auto* type = types_.function(types_.builtin(TypeKind::Int), {}, false);
        auto* compound = unit_.create<Compound>(range(8, 40), unit_.keep(body));
        unit_.declarations.push_back(
            unit_.create<Function>(range(0, 40), "f", SourceLocation{file_, 4}, type, compound));
    }

    std::string dumped() const {
        std::ostringstream output;
        dump(unit_, sources_, output);
        return output.str();
    }

    SourceManager sources_;
    FileId file_ = sources_.add("a.cpp", "int f() { return 0x2A; { return; }\n\"a\"} ");
    TypeContext types_;
    TranslationUnit unit_;
};

}  // namespace

TEST_F(DumpTest, WritesEveryNodeInsideItsParent) {
    Literal* number = literal(TokenKind::IntegerLiteral, 17, 21);
    number->type = types_.builtin(TypeKind::UnsignedInt);
    number->integer = 42;
    auto* converted = unit_.create<ImplicitConversion>(number, types_.builtin(TypeKind::Int));
    auto* inner = unit_.create<Return>(range(25, 32), nullptr);
    addFunction(
        {unit_.create<Return>(range(10, 22), converted),
         unit_.create<Compound>(range(23, 34), unit_.keep(std::vector<Statement*>{inner}))});

    EXPECT_EQ(dumped(),
              "TranslationUnit\n"
              "  Function f «int ()» <a.cpp:1:1-2:6>\n"
              "    Compound <a.cpp:1:9-2:6>\n"
              "      Return <a.cpp:1:11-1:23>\n"
              "        ImplicitConversion «int» <a.cpp:1:18-1:22>\n"
              "          Literal 42 «unsigned int» <a.cpp:1:18-1:22>\n"
              "      Compound <a.cpp:1:24-1:35>\n"
              "        Return <a.cpp:1:26-1:33>\n");
}

TEST_F(DumpTest, WritesTheValueOfALiteralOnceItHasOne) {
    Literal* unread = literal(TokenKind::IntegerLiteral, 17, 21);
    Literal* negative = literal(TokenKind::CharacterLiteral, 17, 21);
    negative->type = types_.builtin(TypeKind::Char);
    negative->integer = static_cast<std::uint64_t>(-1);
    Literal* big = literal(TokenKind::IntegerLiteral, 17, 21);
    big->type = types_.builtin(TypeKind::UnsignedLongLong);
    big->integer = static_cast<std::uint64_t>(-1);
    Literal* text = literal(TokenKind::StringLiteral, 35, 38);
    text->type = types_.arrayOf(types_.builtin(TypeKind::Char), 2);
    addFunction(
        {unit_.create<Return>(range(10, 22), unread), unit_.create<Return>(range(10, 22), negative),
         unit_.create<Return>(range(10, 22), big), unit_.create<Return>(range(10, 22), text)});

    EXPECT_EQ(dumped(),
              "TranslationUnit\n"
              "  Function f «int ()» <a.cpp:1:1-2:6>\n"
              "    Compound <a.cpp:1:9-2:6>\n"
              "      Return <a.cpp:1:11-1:23>\n"
              "        Literal 0x2A <a.cpp:1:18-1:22>\n"
              "      Return <a.cpp:1:11-1:23>\n"
              "        Literal -1 «char» <a.cpp:1:18-1:22>\n"
              "      Return <a.cpp:1:11-1:23>\n"
              "        Literal 18446744073709551615 «unsigned long long» <a.cpp:1:18-1:22>\n"
              "      Return <a.cpp:1:11-1:23>\n"
              "        Literal \"a\" «char[2]» <a.cpp:2:1-2:4>\n");
}

// Whoever adds a node and forgets the dump finds out here, and not in a tree with holes.
TEST_F(DumpTest, RefusesANodeThatItDoesNotKnow) {
    auto* unknown = unit_.create<Return>(range(10, 22), nullptr);
    unknown->kind = std::bit_cast<StatementKind>(std::uint8_t{200});
    addFunction({unknown});
    EXPECT_THROW(dumped(), cpp20::compiler::utils::InternalError);
}
