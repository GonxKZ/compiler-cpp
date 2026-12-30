#include <compiler/symbols/Scope.h>

namespace cpp20::compiler::symbols {

const Symbol* Scope::declare(const Symbol& symbol) {
    const auto [entry, isNew] = symbols_.try_emplace(symbol.name, symbol);
    return isNew ? nullptr : &entry->second;
}

}  // namespace cpp20::compiler::symbols
