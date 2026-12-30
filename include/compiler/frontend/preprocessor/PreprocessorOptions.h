#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace cpp20::compiler::frontend {

// A -D or a -U of the command.
struct MacroOption {
    std::string name;
    std::optional<std::string> value;  // nothing in a -U

    bool operator==(const MacroOption&) const = default;
};

struct PreprocessorOptions {
    std::vector<std::filesystem::path> includeFolders;  // each -I
    // In the order of the command, because the last one about a name is the one that counts.
    std::vector<MacroOption> macros;
};

// Read what goes after -D and -U. `X` is `X=1`. Nothing if no macro can have that name.
std::optional<MacroOption> readDefinition(std::string_view text);
std::optional<MacroOption> readRemoval(std::string_view text);

}  // namespace cpp20::compiler::frontend
