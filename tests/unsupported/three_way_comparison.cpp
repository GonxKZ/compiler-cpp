// A single comparison that says which one is smaller, or that they are equal.
//
// unsupported: 19 operador <=>

namespace std {
struct strong_ordering {
    int value;
    static const strong_ordering less, equal, equivalent, greater;
};
constexpr strong_ordering strong_ordering::less = {-1};
constexpr strong_ordering strong_ordering::equal = {0};
constexpr strong_ordering strong_ordering::equivalent = {0};
constexpr strong_ordering strong_ordering::greater = {1};
}  // namespace std

int main() {
    int a = 5;
    int b = 7;
    return (a <=> b).value + 1;
}
