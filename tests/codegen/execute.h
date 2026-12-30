#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <system_error>
#include <vector>

#ifdef _WIN32
// Otherwise it takes the names of std::min and std::max.
#define NOMINMAX
#include <windows.h>
#else
#include <sys/mman.h>

#include <cerrno>
#endif

namespace cpp20::compiler::backend::codegen {

// The code is for Windows x64, but the processor does not know it. Another system can call it
// too if the call is written as in Windows.
#ifdef _WIN32
template <typename Result>
using WindowsFunction = Result (*)();
#else
template <typename Result>
using WindowsFunction = Result(__attribute__((ms_abi)) *)();
#endif

// Runs the code of a function inside the test, and returns what it returns.
template <typename Result>
#ifdef __clang__
// Clang looks for the type of the function in the bytes before its code, which are not ours.
__attribute__((no_sanitize("function")))
#endif
Result execute(const std::vector<std::uint8_t>& code) {
#ifdef _WIN32
    void* memory = VirtualAlloc(nullptr, code.size(), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    DWORD previous = 0;
    if (memory == nullptr) {
        throw std::system_error(static_cast<int>(GetLastError()), std::system_category());
    }
    std::memcpy(memory, code.data(), code.size());
    VirtualProtect(memory, code.size(), PAGE_EXECUTE_READ, &previous);
    FlushInstructionCache(GetCurrentProcess(), memory, code.size());
    const Result result = reinterpret_cast<WindowsFunction<Result>>(memory)();
    VirtualFree(memory, 0, MEM_RELEASE);
#else
    void* memory =
        mmap(nullptr, code.size(), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) {
        throw std::system_error(errno, std::generic_category());
    }
    std::memcpy(memory, code.data(), code.size());
    if (mprotect(memory, code.size(), PROT_READ | PROT_EXEC) != 0) {
        throw std::system_error(errno, std::generic_category());
    }
    const Result result = reinterpret_cast<WindowsFunction<Result>>(memory)();
    munmap(memory, code.size());
#endif
    return result;
}

}  // namespace cpp20::compiler::backend::codegen
