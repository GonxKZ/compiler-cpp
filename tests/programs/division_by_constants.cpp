// A division by a constant can be done without dividing, and the negative numbers are where
// that goes wrong.
//
// rows: N1-06, N1-19
// output:
//   -9: -4 -2 -3 4 -9
//   -9: -1 -1 0 -1 0
//   -6: -3 -1 -2 3 -6
//   -6: 0 -2 0 0 0
//   -3: -1 0 -1 1 -3
//   -3: -1 -3 0 -1 0
//   0: 0 0 0 0 0
//   0: 0 0 0 0 0
//   3: 1 0 1 -1 3
//   3: 1 3 0 1 0
//   6: 3 1 2 -3 6
//   6: 0 2 0 0 0
//   9: 4 2 3 -4 9
//   9: 1 1 0 1 0
//   4294967290: 2147483645 1431655763 268435455 10
//   4294967285: 2147483642 1431655761 268435455 5
//   4294967280: 2147483640 1431655760 268435455 0

extern "C" int printf(const char*, ...);

int main() {
    for (int n = -9; n <= 9; n += 3) {
        printf("%d: %d %d %d %d %d\n", n, n / 2, n / 4, n / 3, n / -2, n / 1);
        printf("%d: %d %d %d %d %d\n", n, n % 2, n % 4, n % 3, n % -2, n % 1);
    }
    for (unsigned int n = 4294967290u; n >= 4294967280u; n -= 5) {
        printf("%u: %u %u %u %u\n", n, n / 2, n / 3, n / 16, n % 16);
    }
    return 0;
}
