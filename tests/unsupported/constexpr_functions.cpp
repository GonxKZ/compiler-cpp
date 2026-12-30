// A factorial that the compiler can compute.
//
// unsupported: 5 funciones constexpr

constexpr int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }

static_assert(factorial(5) == 120);

int main() { return factorial(4); }
