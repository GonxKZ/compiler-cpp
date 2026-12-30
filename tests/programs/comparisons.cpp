// The six comparisons, with the pairs of values where a mistake would be seen.
//
// rows: N1-08
// output:
//   1 2: 0 1 0 0 1 1
//   2 2: 1 0 0 1 0 1
//   -1 1: 0 1 0 0 1 1
//   -2147483648 2147483647: 0 1 0 0 1 1
//   1 4294967295: 0 1 0 0 1 1
//   2147483648 2147483647: 0 1 1 1 0 0
//   4294967296 0: 0 1 1 1 0 0
//   -9223372036854775808 1: 0 1 0 0 1 1

extern "C" int printf(const char*, ...);

void compare(int a, int b) {
    printf("%d %d: %d %d %d %d %d %d\n", a, b, a == b, a != b, a > b, a >= b, a < b, a <= b);
}

void compare_unsigned(unsigned int a, unsigned int b) {
    printf("%u %u: %d %d %d %d %d %d\n", a, b, a == b, a != b, a > b, a >= b, a < b, a <= b);
}

void compare_wide(long long a, long long b) {
    printf("%lld %lld: %d %d %d %d %d %d\n", a, b, a == b, a != b, a > b, a >= b, a < b, a <= b);
}

int main() {
    compare(1, 2);
    compare(2, 2);
    compare(-1, 1);
    // Subtracting these two overflows, so the comparison cannot be only a subtraction.
    compare(-2147483647 - 1, 2147483647);
    compare_unsigned(1, 4294967295u);
    compare_unsigned(2147483648u, 2147483647u);
    // These two have the same 32 first bits.
    compare_wide(4294967296, 0);
    compare_wide(-9223372036854775807 - 1, 1);
    return 0;
}
