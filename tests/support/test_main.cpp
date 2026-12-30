#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

namespace {

// Both tests write the same name. They pass only if each one starts in its own
// empty folder, also when CTest runs them at the same time.
void expectOwnFolder() {
    EXPECT_TRUE(std::filesystem::is_empty("."));
    std::ofstream("same-name.txt") << "text";
    EXPECT_FALSE(std::filesystem::is_empty("."));
}

}  // namespace

TEST(OwnFolderTest, IsEmptyForTheFirstTest) { expectOwnFolder(); }

TEST(OwnFolderTest, IsEmptyForTheSecondTest) { expectOwnFolder(); }

TEST(ToolsTest, AProgramGetsThePathOfEachTool) {
    EXPECT_TRUE(std::filesystem::exists(SOME_TOOL)) << SOME_TOOL;
    EXPECT_STREQ(MISSING_TOOL, "");
}
