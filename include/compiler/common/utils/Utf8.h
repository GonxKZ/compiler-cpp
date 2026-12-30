#pragma once

#include <cstddef>
#include <string_view>

namespace cpp20::compiler::utils {

struct Utf8Character {
    char32_t value = 0;
    std::size_t length = 0;  // in bytes. 0 if the text does not start with a character
};

// The first character of a text, which cannot be empty.
Utf8Character decodeUtf8(std::string_view text);

}  // namespace cpp20::compiler::utils
