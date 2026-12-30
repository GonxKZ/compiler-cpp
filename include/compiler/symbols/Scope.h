#pragma once

#include <compiler/common/diagnostics/SourceLocation.h>
#include <compiler/types/Type.h>

#include <string_view>
#include <unordered_map>

namespace cpp20::compiler::symbols {

// What the program declares with a name.
struct Symbol {
    std::string_view name;  // from the tree, which has to live longer
    const types::Type* type = nullptr;
    diagnostics::SourceLocation location;  // of the name, where it is declared
};

// The names of a part of the program.
class Scope {
public:
    // Adds a name. If it is already taken, changes nothing and returns who has it.
    const Symbol* declare(const Symbol& symbol);

private:
    std::unordered_map<std::string_view, Symbol> symbols_;
};

}  // namespace cpp20::compiler::symbols
