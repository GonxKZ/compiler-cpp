// Colours are only for whoever reads the errors in a terminal. Only on Linux, where a test can
// make one.

#include <fcntl.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <pty.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <string>
#include <system_error>

#include "run_driver.h"

using namespace cpp20::compiler::driver;
using testing::HasSubstr;
using testing::Not;

namespace {

constexpr const char* RED = "\x1B[1;31m";

// Puts another file in the place of the standard error while the object lives.
class StandardError {
public:
    explicit StandardError(int file) : previous_(dup(STDERR_FILENO)) {
        if (file < 0 || previous_ < 0 || dup2(file, STDERR_FILENO) < 0) {
            throw std::system_error(errno, std::generic_category());
        }
    }
    ~StandardError() {
        dup2(previous_, STDERR_FILENO);
        close(previous_);
    }
    StandardError(const StandardError&) = delete;
    StandardError& operator=(const StandardError&) = delete;

private:
    int previous_;
};

void forbidColors() {
    // NOLINTNEXTLINE(concurrency-mt-unsafe): there are no other threads.
    setenv("NO_COLOR", "1", 1);
}

void allowColors() {
    // NOLINTNEXTLINE(concurrency-mt-unsafe): there are no other threads.
    unsetenv("NO_COLOR");
}

std::string errorsOfAProgram() {
    write("a.cpp", "int main() { return 42 }\n");
    return runDriver({"-fsyntax-only", "a.cpp"}).err;
}

}  // namespace

TEST(ColorTest, OnlyATerminalGetsColors) {
    allowColors();  // whoever runs the tests can have the variable
    int screen = -1;
    int terminal = -1;
    ASSERT_EQ(openpty(&screen, &terminal, nullptr, nullptr, nullptr), 0);
    const int file = open("errors.txt", O_WRONLY | O_CREAT | O_CLOEXEC, 0600);
    {
        const StandardError replaced(terminal);
        EXPECT_THAT(errorsOfAProgram(), HasSubstr(RED));
        // https://no-color.org
        forbidColors();
        EXPECT_THAT(errorsOfAProgram(), Not(HasSubstr("\x1B")));
        allowColors();
    }
    {
        const StandardError replaced(file);
        EXPECT_THAT(errorsOfAProgram(), Not(HasSubstr("\x1B")));
    }
    close(file);
    close(terminal);
    close(screen);
}
