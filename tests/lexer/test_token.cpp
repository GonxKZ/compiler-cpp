#include <compiler/frontend/lexer/Token.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "lexing.h"

using namespace cpp20::compiler::frontend;
using testing::ElementsAre;

namespace {

std::vector<std::string> split(const std::string& text) {
    std::istringstream stream(text);
    std::vector<std::string> words;
    for (std::string word; stream >> word;) {
        words.push_back(word);
    }
    return words;
}

}  // namespace

// [lex.operators], without the words. The kind of each one is the one of its first spelling.
TEST(TokenTest, KnowsEveryPunctuator) {
    const std::vector<std::string> punctuators = split(
        "{ } [ ] ( ) <: :> <% %> ; : ... ? :: . .* -> ->* ~ ! + - * / % ^ & | = += -= *= /= %= "
        "^= &= |= == != < > <= >= <=> && || << >> <<= >>= ++ -- , # ## %: %:%:");
    ASSERT_EQ(punctuators.size(), 58u);

    const std::vector<std::pair<std::string, std::string>> alternatives{
        {"<:", "["}, {":>", "]"}, {"<%", "{"}, {"%>", "}"}, {"%:", "#"}, {"%:%:", "##"}};
    for (const std::string& punctuator : punctuators) {
        const Lexed lexed("a" + punctuator + "b;");
        ASSERT_THAT(lexed.spellings(), ElementsAre("a", punctuator, "b", ";"));

        std::string first = punctuator;
        for (const auto& [alternative, main] : alternatives) {
            first = punctuator == alternative ? main : first;
        }
        EXPECT_EQ(describe(lexed.tokens[1].kind), "«" + first + "»");
        EXPECT_FALSE(isKeyword(lexed.tokens[1].kind));
        EXPECT_EQ(lexed.errors.str(), "");
    }
}

// [lex.key]
TEST(TokenTest, KnowsEveryKeyword) {
    const std::vector<std::string> keywords = split(
        "alignas alignof asm auto bool break case catch char char8_t char16_t char32_t class "
        "concept const consteval constexpr constinit const_cast continue co_await co_return "
        "co_yield decltype default delete do double dynamic_cast else enum explicit export extern "
        "false float for friend goto if inline int long mutable namespace new noexcept nullptr "
        "operator private protected public register reinterpret_cast requires return short signed "
        "sizeof static static_assert static_cast struct switch template this thread_local throw "
        "true try typedef typeid typename union unsigned using virtual void volatile wchar_t "
        "while");
    ASSERT_EQ(keywords.size(), 81u);

    for (const std::string& keyword : keywords) {
        const Lexed lexed(keyword + "\n");
        ASSERT_THAT(lexed.spellings(), ElementsAre(keyword));
        EXPECT_TRUE(isKeyword(lexed.tokens[0].kind)) << keyword;
        EXPECT_EQ(describe(lexed.tokens[0].kind), "«" + keyword + "»");
    }
}

// [lex.digraph]: they are the operators, with letters.
TEST(TokenTest, KnowsTheWordsThatAreOperators) {
    const std::vector<std::pair<std::string, TokenKind>> words{
        {"and", TokenKind::LogicalAnd},   {"and_eq", TokenKind::AndAssign},
        {"bitand", TokenKind::BitAnd},    {"bitor", TokenKind::BitOr},
        {"compl", TokenKind::BitNot},     {"not", TokenKind::LogicalNot},
        {"not_eq", TokenKind::NotEqual},  {"or", TokenKind::LogicalOr},
        {"or_eq", TokenKind::OrAssign},   {"xor", TokenKind::BitXor},
        {"xor_eq", TokenKind::XorAssign},
    };
    for (const auto& [word, kind] : words) {
        EXPECT_THAT(Lexed(word).kinds(), ElementsAre(kind)) << word;
    }
}

TEST(TokenTest, OtherWordsAreNames) {
    for (const std::string word : {"final", "override", "import", "module",  // only in some places
                                   "x", "_", "_1", "Int", "INT", "int_", "ints", "in", "whil",
                                   "whilee", "R", "u8", "L", "zzz"}) {
        const Lexed lexed(word);
        EXPECT_THAT(lexed.kinds(), ElementsAre(TokenKind::Identifier)) << word;
        EXPECT_THAT(lexed.spellings(), ElementsAre(word));
    }
}

TEST(TokenTest, NamesWhatCanBeWrittenInManyWays) {
    EXPECT_EQ(describe(TokenKind::EndOfFile), "el final del archivo");
    EXPECT_EQ(describe(TokenKind::Identifier), "un nombre");
    EXPECT_EQ(describe(TokenKind::StringLiteral), "una cadena");
}

// https://en.cppreference.com/w/cpp/language/operator_precedence, a group for each level.
TEST(TokenTest, OperatorsBindInTheOrderOfCpp) {
    const std::vector<std::pair<int, std::string>> levels{
        {1, "::"},        {2, "++ -- . ->"},
        {3, "! ~"},       {4, ".* ->*"},
        {5, "* / %"},     {6, "+ -"},
        {7, "<< >>"},     {8, "<=>"},
        {9, "< <= > >="}, {10, "== !="},
        {11, "&"},        {12, "^"},
        {13, "|"},        {14, "&&"},
        {15, "||"},       {16, "? = += -= *= /= %= <<= >>= &= ^= |="},
        {17, ","},        {0, "( ) [ ] { } ; : ... # ##"},
    };
    for (const auto& [level, operators] : levels) {
        for (const std::string& text : split(operators)) {
            EXPECT_EQ(precedence(matchPunctuator(text).kind), level) << text;
        }
    }
    EXPECT_EQ(precedence(TokenKind::Identifier), 0);
}

TEST(TokenTest, KnowsHowManyOperandsAnOperatorTakes) {
    const std::vector<std::string> unary = split("+ - * & ~ ! ++ --");
    const std::vector<std::string> assignment = split("= += -= *= /= %= <<= >>= &= ^= |=");
    std::vector<std::string> binary =
        split(".* ->* * / % + - << >> <=> < <= > >= == != & ^ | && || ,");
    binary.insert(binary.end(), assignment.begin(), assignment.end());

    for (const std::string& text :
         split("{ } [ ] ( ) ; : ... ? :: . .* -> ->* ~ ! + - * / % ^ & | = += -= *= /= %= ^= &= |= "
               "== != < > <= >= <=> && || << >> <<= >>= ++ -- , # ##")) {
        const TokenKind kind = matchPunctuator(text).kind;
        const auto isIn = [&text](const std::vector<std::string>& list) {
            return std::find(list.begin(), list.end(), text) != list.end();
        };
        EXPECT_EQ(isUnaryOperator(kind), isIn(unary)) << text;
        EXPECT_EQ(isBinaryOperator(kind), isIn(binary)) << text;
        EXPECT_EQ(isAssignmentOperator(kind), isIn(assignment)) << text;
    }
}

TEST(TokenTest, FindsNoPunctuatorInOtherTexts) {
    for (const std::string text : {"", "a", "@", "1", " +"}) {
        EXPECT_EQ(matchPunctuator(text).length, 0u) << text;
    }
}
