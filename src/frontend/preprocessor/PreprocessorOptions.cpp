#include <compiler/frontend/preprocessor/PreprocessorOptions.h>

#include <algorithm>
#include <cstddef>

namespace cpp20::compiler::frontend {

namespace {

// Letters that are not in ASCII are for the preprocessor to judge.
bool canBeInName(char character) {
    return (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') ||
           (character >= '0' && character <= '9') || character == '_' ||
           static_cast<unsigned char>(character) >= 0x80;
}

bool isName(std::string_view text) {
    return !text.empty() && !(text[0] >= '0' && text[0] <= '9') &&
           std::ranges::all_of(text, canBeInName);
}

}  // namespace

std::optional<MacroOption> readDefinition(std::string_view text) {
    const std::size_t separator = text.find('=');
    const std::string_view name = text.substr(0, separator);
    if (!isName(name)) {
        return std::nullopt;
    }
    const std::string_view value =
        separator == std::string_view::npos ? "1" : text.substr(separator + 1);
    return MacroOption{std::string(name), std::string(value)};
}

std::optional<MacroOption> readRemoval(std::string_view text) {
    if (!isName(text)) {
        return std::nullopt;
    }
    return MacroOption{std::string(text), std::nullopt};
}

}  // namespace cpp20::compiler::frontend
