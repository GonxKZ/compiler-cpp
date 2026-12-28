// main() of every GoogleTest program. It runs each test in its own empty folder,
// so that a test can write files without finding or leaving any other.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <random>
#include <string>

namespace {

namespace fs = std::filesystem;

class OwnFolder : public testing::EmptyTestEventListener {
    void OnTestStart(const testing::TestInfo&) override {
        previous_ = fs::current_path();
        std::random_device random;
        do {
            folder_ = previous_ / ("test-" + std::to_string(random()));
        } while (!fs::create_directory(folder_));
        fs::current_path(folder_);
    }

    void OnTestEnd(const testing::TestInfo&) override {
        // Windows does not delete the current folder, so leave it first.
        fs::current_path(previous_);
        fs::remove_all(folder_);
    }

    fs::path previous_;
    fs::path folder_;
};

}  // namespace

int main(int argc, char** argv) {
    testing::InitGoogleMock(&argc, argv);
    testing::UnitTest::GetInstance()->listeners().Append(new OwnFolder);
    return RUN_ALL_TESTS();
}
