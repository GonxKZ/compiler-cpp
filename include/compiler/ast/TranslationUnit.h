#pragma once

#include <compiler/ast/Declaration.h>

#include <memory>
#include <memory_resource>
#include <new>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace cpp20::compiler::ast {

// The tree of a file and of what it includes. Everything in it is in one arena, and goes away
// at once with it.
class TranslationUnit {
public:
    template <typename Node, typename... Arguments>
    Node* create(Arguments&&... arguments) {
        static_assert(std::is_trivially_destructible_v<Node>, "nobody calls the destructor");
        void* place = arena_.allocate(sizeof(Node), alignof(Node));
        return new (place) Node(std::forward<Arguments>(arguments)...);
    }

    // Copies that live as long as the tree, for the lists and the texts of its nodes.
    template <typename Item>
    std::span<Item> keep(const std::vector<Item>& items) {
        return copy(std::span(items));
    }
    std::string_view keep(std::string_view text) {
        const std::span<char> kept = copy(std::span(text));
        return {kept.data(), kept.size()};
    }

    std::vector<Declaration*> declarations;

private:
    template <typename Item>
    std::span<Item> copy(std::span<const Item> items) {
        static_assert(std::is_trivially_copyable_v<Item>);
        void* place = arena_.allocate(items.size_bytes(), alignof(Item));
        const std::span<Item> kept(static_cast<Item*>(place), items.size());
        std::ranges::uninitialized_copy(items, kept);
        return kept;
    }

    std::pmr::monotonic_buffer_resource arena_;
};

}  // namespace cpp20::compiler::ast
