#include <compiler/ast/TranslationUnit.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <string>
#include <vector>

using namespace cpp20::compiler::ast;

TEST(TranslationUnitTest, KeepsItsOwnCopyOfTheTextsAndTheLists) {
    TranslationUnit unit;
    std::string name = "main";
    std::vector<int> numbers{1, 2, 3};
    const std::string_view keptName = unit.keep(name);
    const std::span<int> keptNumbers = unit.keep(numbers);
    name = "xxxx";
    numbers = {4, 5, 6};

    EXPECT_EQ(keptName, "main");
    EXPECT_EQ(std::vector(keptNumbers.begin(), keptNumbers.end()), (std::vector{1, 2, 3}));
    EXPECT_EQ(unit.keep(std::string_view()), "");
    EXPECT_TRUE(unit.keep(std::vector<int>()).empty());
}

// The nodes do not move when others arrive, and each one is where its type needs.
TEST(TranslationUnitTest, ANodeStaysWhereItIs) {
    TranslationUnit unit;
    auto* first = unit.create<Return>(cpp20::compiler::diagnostics::SourceRange{}, nullptr);
    std::vector<Statement*> many;
    for (int i = 0; i < 10'000; ++i) {
        unit.keep(std::string_view("a"));
        many.push_back(unit.create<Return>(cpp20::compiler::diagnostics::SourceRange{}, nullptr));
        ASSERT_EQ(reinterpret_cast<std::uintptr_t>(many.back()) % alignof(Return), 0u);
    }
    auto* compound =
        unit.create<Compound>(cpp20::compiler::diagnostics::SourceRange{}, unit.keep(many));

    EXPECT_EQ(first->kind, StatementKind::Return);
    ASSERT_EQ(compound->body.size(), many.size());
    EXPECT_EQ(compound->body.back(), many.back());
}
