#include <compare>

struct Version {
    int mayor = 0;
    int menor = 0;
    auto operator<=>(const Version&) const = default;
};

int main() {
    Version a{.mayor = 1, .menor = 2};
    Version b{1, 3};
    return (a <=> b) < 0 ? 0 : 1;
}
