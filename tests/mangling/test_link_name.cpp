#include <compiler/backend/mangling/LinkName.h>
#include <compiler/types/TypeContext.h>
#include <gtest/gtest.h>

using namespace cpp20::compiler::backend::mangling;
using cpp20::compiler::types::TypeContext;
using cpp20::compiler::types::TypeKind;

// These two names do not change when the others are the ones of MSVC.
TEST(LinkNameTest, MainAndExternCKeepTheirNames) {
    TypeContext types;
    const auto* type = types.function(types.builtin(TypeKind::Int), {}, false);
    EXPECT_EQ(linkName({.name = "main", .namespaces = {}, .type = type}), "main");
    EXPECT_EQ(linkName({.name = "ExitProcess", .namespaces = {}, .type = type, .isExternC = true}),
              "ExitProcess");
}
