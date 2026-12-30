#include "Terminal.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>

#include <cstdlib>
#endif

namespace cpp20::compiler::driver {

bool canShowColor() {
#ifdef _WIN32
    // A console that has not asked for colours writes the codes as they are. Asking for them
    // here would also change it for the programs that come after.
    DWORD mode = 0;
    return GetEnvironmentVariableW(L"NO_COLOR", nullptr, 0) == 0 &&
           GetConsoleMode(GetStdHandle(STD_ERROR_HANDLE), &mode) != 0 &&
           (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
#else
    // NOLINTNEXTLINE(concurrency-mt-unsafe): nothing in this program changes the environment.
    return std::getenv("NO_COLOR") == nullptr && isatty(STDERR_FILENO) != 0;
#endif
}

}  // namespace cpp20::compiler::driver
