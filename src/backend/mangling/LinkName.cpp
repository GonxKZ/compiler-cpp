#include <compiler/backend/mangling/LinkName.h>

namespace cpp20::compiler::backend::mangling {

std::string linkName(const Entity& entity) {
    // It is not yet the one that MSVC gives, so what this compiler makes only links with itself
    // and with C.
    return std::string(entity.name);
}

}  // namespace cpp20::compiler::backend::mangling
