#include <compiler/symbols/Scope.h>
#include <compiler/types/TypeContext.h>
#include <gtest/gtest.h>

using namespace cpp20::compiler::symbols;
using cpp20::compiler::diagnostics::SourceLocation;
using cpp20::compiler::types::TypeContext;
using cpp20::compiler::types::TypeKind;

TEST(ScopeTest, KeepsTheFirstOneThatTakesAName) {
    TypeContext types;
    const auto* type = types.function(types.builtin(TypeKind::Int), {}, false);

    Scope scope;
    EXPECT_EQ(scope.declare({"f", type, {1, 4}}), nullptr);
    EXPECT_EQ(scope.declare({"g", type, {1, 20}}), nullptr);
    for (int i = 0; i < 2; ++i) {
        const Symbol* first = scope.declare({"f", type, {1, 40}});
        ASSERT_NE(first, nullptr);
        EXPECT_EQ(first->name, "f");
        EXPECT_EQ(first->type, type);
        EXPECT_EQ(first->location, (SourceLocation{1, 4}));
    }

    Scope other;
    EXPECT_EQ(other.declare({"f", type, {1, 60}}), nullptr);
}
