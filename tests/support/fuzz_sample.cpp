#include <cstddef>
#include <cstdint>

// Sample for the throwaway pull request: a libFuzzer program that finds a crash.
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    if (size >= 3 && data[0] == 'B' && data[1] == 'U' && data[2] == 'G') __builtin_trap();
    return 0;
}
