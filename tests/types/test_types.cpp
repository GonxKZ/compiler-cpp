#include <compiler/common/utils/InternalError.h>
#include <compiler/types/TargetInfo.h>
#include <compiler/types/TypeContext.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace cpp20::compiler::types;
using cpp20::compiler::utils::InternalError;

namespace {

class TypeContextTest : public testing::Test {
protected:
    const Type* constant(const Type* type) { return types_.qualified(type, true, false); }

    TypeContext types_;
    const Type* int_ = types_.builtin(TypeKind::Int);
    const Type* char_ = types_.builtin(TypeKind::Char);
    const Type* void_ = types_.builtin(TypeKind::Void);
};

}  // namespace

// What Clang gives for x86_64-pc-windows-msvc.
TEST_F(TypeContextTest, MeasuresLikeWindows) {
    struct Case {
        TypeKind kind;
        std::string name;
        std::uint64_t size;
        bool isSigned;
    };
    for (const Case& expected : std::vector<Case>{
             {TypeKind::Bool, "bool", 1, false},
             {TypeKind::Char, "char", 1, true},
             {TypeKind::SignedChar, "signed char", 1, true},
             {TypeKind::UnsignedChar, "unsigned char", 1, false},
             {TypeKind::Short, "short", 2, true},
             {TypeKind::UnsignedShort, "unsigned short", 2, false},
             {TypeKind::Int, "int", 4, true},
             {TypeKind::UnsignedInt, "unsigned int", 4, false},
             {TypeKind::Long, "long", 4, true},
             {TypeKind::UnsignedLong, "unsigned long", 4, false},
             {TypeKind::LongLong, "long long", 8, true},
             {TypeKind::UnsignedLongLong, "unsigned long long", 8, false},
             {TypeKind::WChar, "wchar_t", 2, false},
             {TypeKind::Char8, "char8_t", 1, false},
             {TypeKind::Char16, "char16_t", 2, false},
             {TypeKind::Char32, "char32_t", 4, false},
         }) {
        const Type* type = types_.builtin(expected.kind);
        EXPECT_EQ(type->toString(), expected.name);
        EXPECT_EQ(TargetInfo::sizeOf(type), expected.size) << expected.name;
        EXPECT_EQ(TargetInfo::alignmentOf(type), expected.size) << expected.name;
        EXPECT_TRUE(type->isInteger()) << expected.name;
        EXPECT_EQ(TargetInfo::isSigned(type), expected.isSigned) << expected.name;
    }

    EXPECT_EQ(TargetInfo::sizeOf(types_.builtin(TypeKind::Float)), 4u);
    EXPECT_EQ(TargetInfo::sizeOf(types_.builtin(TypeKind::Double)), 8u);
    EXPECT_FALSE(types_.builtin(TypeKind::Double)->isInteger());
    EXPECT_EQ(TargetInfo::sizeOf(types_.builtin(TypeKind::NullPtr)), 8u);
    EXPECT_FALSE(types_.builtin(TypeKind::NullPtr)->isInteger());
    EXPECT_EQ(TargetInfo::sizeOf(types_.pointerTo(char_)), 8u);
    EXPECT_EQ(TargetInfo::alignmentOf(types_.pointerTo(char_)), 8u);
    EXPECT_EQ(TargetInfo::sizeOf(constant(int_)), 4u);
}

TEST_F(TypeContextTest, MeasuresArrays) {
    const Type* row = types_.arrayOf(types_.builtin(TypeKind::Short), 3);
    EXPECT_EQ(TargetInfo::sizeOf(row), 6u);
    EXPECT_EQ(TargetInfo::sizeOf(types_.arrayOf(row, 5)), 30u);
    EXPECT_EQ(TargetInfo::alignmentOf(types_.arrayOf(row, 5)), 2u);
}

TEST_F(TypeContextTest, SomeTypesHaveNoSize) {
    EXPECT_EQ(TargetInfo::sizeOf(void_), std::nullopt);
    EXPECT_EQ(TargetInfo::sizeOf(types_.function(int_, {}, false)), std::nullopt);
    EXPECT_EQ(TargetInfo::sizeOf(types_.arrayOf(int_, std::nullopt)), std::nullopt);
    // 2^62 of 4 bytes are 0 if nobody watches the multiplication.
    EXPECT_EQ(TargetInfo::sizeOf(types_.arrayOf(int_, std::uint64_t{1} << 62)), std::nullopt);
}

TEST_F(TypeContextTest, EqualTypesAreTheSamePointer) {
    const auto build = [this] {
        const Type* text = types_.pointerTo(constant(char_));
        const Type* rows = types_.arrayOf(types_.arrayOf(int_, 3), std::nullopt);
        return types_.function(types_.pointerTo(rows), {text, int_}, true);
    };
    EXPECT_EQ(build(), build());
    EXPECT_EQ(types_.builtin(TypeKind::Int), int_);
    EXPECT_EQ(types_.qualified(constant(int_), false, true), types_.qualified(int_, true, true));
}

TEST_F(TypeContextTest, DifferentTypesAreDifferentPointers) {
    const std::vector<const Type*> all{
        void_,
        int_,
        types_.builtin(TypeKind::Long),
        constant(int_),
        types_.qualified(int_, false, true),
        types_.qualified(int_, true, true),
        types_.pointerTo(int_),
        types_.pointerTo(constant(int_)),
        constant(types_.pointerTo(int_)),
        types_.arrayOf(int_, 3),
        types_.arrayOf(int_, 4),
        types_.arrayOf(int_, std::nullopt),
        types_.function(int_, {}, false),
        types_.function(int_, {}, true),
        types_.function(int_, {int_}, false),
        types_.function(int_, {int_, int_}, false),
        types_.function(void_, {int_}, false),
    };
    for (std::size_t i = 0; i < all.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            EXPECT_NE(all[i], all[j]) << all[i]->toString() << " and " << all[j]->toString();
        }
    }
}

TEST_F(TypeContextTest, SaysWhatEachTypeIsMadeOf) {
    const Type* pointer = types_.qualified(types_.pointerTo(constant(char_)), false, true);
    EXPECT_EQ(pointer->kind(), TypeKind::Pointer);
    EXPECT_FALSE(pointer->isConst());
    EXPECT_TRUE(pointer->isVolatile());
    EXPECT_EQ(pointer->pointee(), constant(char_));
    EXPECT_EQ(pointer->pointee()->unqualified(), char_);
    EXPECT_EQ(pointer->unqualified(), types_.pointerTo(constant(char_)));

    const Type* array = types_.arrayOf(int_, 3);
    EXPECT_EQ(array->element(), int_);
    EXPECT_EQ(array->length(), 3u);
    EXPECT_EQ(types_.arrayOf(int_, std::nullopt)->length(), std::nullopt);

    const Type* function = types_.function(void_, {int_, pointer}, true);
    EXPECT_EQ(function->result(), void_);
    EXPECT_TRUE(function->isVariadic());
    ASSERT_EQ(function->parameters().size(), 2u);
    EXPECT_EQ(function->parameters()[0], int_);
}

// [dcl.fct]/5: what the caller passes. The function sees its own const when it runs.
TEST_F(TypeContextTest, AFunctionReceivesPointersInsteadOfArraysAndFunctions) {
    const Type* callback = types_.function(void_, {}, false);
    const Type* function = types_.function(
        int_,
        {types_.arrayOf(constant(char_), std::nullopt), callback, constant(types_.pointerTo(int_))},
        false);
    EXPECT_EQ(function, types_.function(int_,
                                        {types_.pointerTo(constant(char_)),
                                         types_.pointerTo(callback), types_.pointerTo(int_)},
                                        false));
}

// [basic.type.qualifier]/3
TEST_F(TypeContextTest, AConstantArrayIsAnArrayOfConstants) {
    EXPECT_EQ(constant(types_.arrayOf(types_.arrayOf(int_, 2), 3)),
              types_.arrayOf(types_.arrayOf(constant(int_), 2), 3));
    EXPECT_TRUE(types_.arrayOf(constant(int_), 3)->isConst());
    EXPECT_EQ(types_.arrayOf(constant(int_), 3)->unqualified(), types_.arrayOf(int_, 3));
}

TEST_F(TypeContextTest, WritesATypeAsItIsDeclared) {
    const Type* row = types_.arrayOf(int_, 3);
    const Type* function = types_.function(int_, {char_, types_.pointerTo(int_)}, true);
    for (const auto& [type, text] : std::vector<std::pair<const Type*, std::string>>{
             {void_, "void"},
             {types_.builtin(TypeKind::NullPtr), "nullptr_t"},
             {types_.qualified(int_, true, true), "const volatile int"},
             {types_.pointerTo(constant(char_)), "const char*"},
             {constant(types_.pointerTo(types_.pointerTo(char_))), "char** const"},
             {row, "int[3]"},
             {types_.arrayOf(row, std::nullopt), "int[][3]"},
             {types_.pointerTo(row), "int (*)[3]"},
             {types_.arrayOf(types_.pointerTo(int_), 3), "int*[3]"},
             {types_.function(void_, {}, true), "void (...)"},
             {function, "int (char, int*, ...)"},
             {constant(types_.pointerTo(function)), "int (* const)(char, int*, ...)"},
             {types_.function(types_.pointerTo(row), {}, false), "int (*())[3]"},
         }) {
        EXPECT_EQ(type->toString(), text);
    }
}

TEST_F(TypeContextTest, RefusesTypesThatCannotExist) {
    const Type* function = types_.function(int_, {}, false);
    const Type* array = types_.arrayOf(int_, 3);

    EXPECT_THROW(types_.arrayOf(void_, 3), InternalError);
    EXPECT_THROW(types_.arrayOf(function, 3), InternalError);
    EXPECT_THROW(types_.arrayOf(types_.arrayOf(int_, std::nullopt), 3), InternalError);
    EXPECT_THROW(types_.function(function, {}, false), InternalError);
    EXPECT_THROW(types_.function(array, {}, false), InternalError);
    EXPECT_THROW(types_.function(int_, {void_}, false), InternalError);
    // These are not basic: they are made of others.
    EXPECT_THROW(types_.builtin(TypeKind::Pointer), InternalError);
    EXPECT_THROW(types_.builtin(TypeKind::Struct), InternalError);
    // And neither of them points to something, has elements or returns anything.
    EXPECT_THROW(static_cast<void>(int_->pointee()), InternalError);
    EXPECT_THROW(static_cast<void>(function->element()), InternalError);
    EXPECT_THROW(static_cast<void>(array->result()), InternalError);
    EXPECT_THROW(static_cast<void>(TargetInfo::alignmentOf(void_)), InternalError);
}
