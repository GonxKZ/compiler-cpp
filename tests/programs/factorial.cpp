// The factorial, which calls itself and writes the results.
//
// rows: N1-14, N1-16
// output:
//   factorial(10) = 3628800
//   1 1 479001600

extern "C" int printf(const char*, ...);

int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }

int main() {
    printf("factorial(10) = %d\n", factorial(10));
    printf("%d %d %d\n", factorial(0), factorial(1), factorial(12));
    return 0;
}
