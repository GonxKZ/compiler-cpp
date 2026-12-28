#include <cstddef>
#include <cstdint>

// Sample for the throwaway pull request: a libFuzzer program that finds nothing.
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* data, std::size_t size) {
    return data != nullptr && size > 4096 ? -1 : 0;
}
