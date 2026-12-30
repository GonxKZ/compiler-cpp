constexpr int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
consteval int cuadrado(int n) { return n * n; }
constinit int global = cuadrado(4);
static_assert(factorial(5) == 120, "factorial");

int main() {
    if constexpr (sizeof(void*) == 8) {
        return global;
    } else {
        return 0;
    }
}
