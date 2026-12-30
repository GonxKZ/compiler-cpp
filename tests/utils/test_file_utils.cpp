#include <compiler/common/utils/FileUtils.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

#ifndef _WIN32
#include <sys/resource.h>

#include <csignal>
#endif

using namespace cpp20::compiler::utils;
namespace fs = std::filesystem;
using testing::ElementsAre;

namespace {

const std::vector<std::uint8_t> BYTES{0x00, 0x0A, 0x0D, 0x1A, 0xFF};
const std::string TEXT("\x00\x0A\x0D\x1A\xFF", 5);

std::string read(const fs::path& path) {
    std::ifstream input(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(input), {}};
}

void write(const fs::path& path, const std::string& text) {
    std::ofstream(path, std::ios::binary) << text;
}

std::vector<std::string> filesHere() {
    std::vector<std::string> names;
    for (const auto& entry : fs::directory_iterator(".")) {
        names.push_back(entry.path().filename().string());
    }
    return names;
}

}  // namespace

TEST(FileUtilsTest, WritesTheBytesAsTheyAre) {
    EXPECT_EQ(writeFile("a.obj", BYTES), "");
    EXPECT_EQ(read("a.obj"), TEXT);
    EXPECT_THAT(filesHere(), ElementsAre("a.obj"));
}

TEST(FileUtilsTest, ReplacesTheFileThatWasThere) {
    write("a.obj", "something longer than the new bytes");
    EXPECT_EQ(writeFile("a.obj", BYTES), "");
    EXPECT_EQ(read("a.obj"), TEXT);
}

TEST(FileUtilsTest, SaysWhyItCannotWrite) {
    fs::create_directory("folder");
    write("folder/inside.txt", "it stays");

    EXPECT_EQ(writeFile("folder", BYTES), "es una carpeta");
    EXPECT_EQ(writeFile("no-folder/a.obj", BYTES), "no existe la carpeta");
    EXPECT_EQ(read("folder/inside.txt"), "it stays");
    EXPECT_THAT(filesHere(), ElementsAre("folder"));
}

#ifndef _WIN32
// The bytes go into the device. A file with its name in its place would be a disaster for
// whoever runs the compiler as root.
TEST(FileUtilsTest, WritesInsideADevice) {
    EXPECT_EQ(writeFile("/dev/null", BYTES), "");
    EXPECT_TRUE(fs::is_character_file("/dev/null"));
    EXPECT_EQ(writeFile("/dev/full", BYTES), "no queda sitio en el disco");
}

TEST(FileUtilsTest, LeavesThePreviousFileIfItCannotFinish) {
    write("a.obj", "the previous one");

    rlimit before{};
    ASSERT_EQ(getrlimit(RLIMIT_FSIZE, &before), 0);
    const rlimit small{.rlim_cur = 100, .rlim_max = before.rlim_max};
    const auto handler = std::signal(SIGXFSZ, SIG_IGN);
    ASSERT_EQ(setrlimit(RLIMIT_FSIZE, &small), 0);
    const std::string problem = writeFile("a.obj", std::vector<std::uint8_t>(100'000));
    setrlimit(RLIMIT_FSIZE, &before);
    std::signal(SIGXFSZ, handler);

    EXPECT_NE(problem, "");
    EXPECT_EQ(read("a.obj"), "the previous one");
    EXPECT_THAT(filesHere(), ElementsAre("a.obj"));
}
#endif

TEST(FileUtilsTest, ExplainsWhatTheSystemSays) {
    EXPECT_EQ(describe(std::make_error_code(std::errc::no_such_file_or_directory)), "no existe");
    EXPECT_EQ(describe(std::make_error_code(std::errc::permission_denied)), "no hay permiso");
    const std::error_code other = std::make_error_code(std::errc::io_error);
    EXPECT_EQ(describe(other), "el sistema dice: " + other.message());
}
