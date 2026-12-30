#include <compiler/frontend/preprocessor/PreprocessorOptions.h>
#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace cpp20::compiler::frontend;

TEST(PreprocessorOptionsTest, ReadsADefinition) {
    const std::vector<std::pair<std::string, MacroOption>> cases{
        {"X", {"X", "1"}},
        {"X=1", {"X", "1"}},
        {"X=", {"X", ""}},
        {"_x9=a=b", {"_x9", "a=b"}},
        {"FILE_NAME=data.cpp", {"FILE_NAME", "data.cpp"}},
        {"ñ=1", {"ñ", "1"}},
    };
    for (const auto& [text, macro] : cases) {
        EXPECT_EQ(readDefinition(text), macro) << text;
    }
}

TEST(PreprocessorOptionsTest, ReadsARemoval) {
    EXPECT_EQ(readRemoval("X"), (MacroOption{"X", std::nullopt}));
}

TEST(PreprocessorOptionsTest, RejectsWhatIsNotTheNameOfAMacro) {
    for (const std::string text : {"", "=1", "9=1", "9X", "A B=1", "F(x)=x", "-c", "a.b"}) {
        EXPECT_EQ(readDefinition(text), std::nullopt) << text;
        EXPECT_EQ(readRemoval(text), std::nullopt) << text;
    }
    EXPECT_EQ(readRemoval("X=1"), std::nullopt);
}
