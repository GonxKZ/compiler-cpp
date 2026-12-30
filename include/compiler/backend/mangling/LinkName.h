#pragma once

#include <compiler/types/Type.h>

#include <string>
#include <string_view>
#include <vector>

namespace cpp20::compiler::backend::mangling {

// A function or a variable, as the program declares it.
struct Entity {
    std::string_view name;
    std::vector<std::string_view> namespaces;  // from the outermost one
    const types::Type* type = nullptr;
    bool isExternC = false;
};

// The name in the object, which is how the linker knows an entity. `main` and what is declared
// `extern "C"` always keep the one of the program.
std::string linkName(const Entity& entity);

}  // namespace cpp20::compiler::backend::mangling
