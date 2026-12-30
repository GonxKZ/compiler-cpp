// Functions that call themselves once, twice and as an argument of another call.
//
// rows: N1-14
// output:
//   55 6765
//   1024 -243 1
//   9 61
//   5000

extern "C" int printf(const char*, ...);

int fibonacci(int n) { return n <= 1 ? n : fibonacci(n - 1) + fibonacci(n - 2); }

int power(int base, int exponent) { return exponent == 0 ? 1 : base * power(base, exponent - 1); }

int ackermann(int m, int n) {
    if (m == 0) {
        return n + 1;
    }
    if (n == 0) {
        return ackermann(m - 1, 1);
    }
    return ackermann(m - 1, ackermann(m, n - 1));
}

int depth(int n) { return n == 0 ? 0 : 1 + depth(n - 1); }

int main() {
    printf("%d %d\n", fibonacci(10), fibonacci(20));
    printf("%d %d %d\n", power(2, 10), power(-3, 5), power(7, 0));
    printf("%d %d\n", ackermann(2, 3), ackermann(3, 3));
    printf("%d\n", depth(5000));
    return 0;
}
