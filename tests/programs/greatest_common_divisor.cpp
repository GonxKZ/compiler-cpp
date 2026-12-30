// The algorithm of Euclid, with a loop and with recursion.
//
// rows: N1-06, N1-14, N1-19
// output:
//   6 1 9
//   3000000021
//   0

extern "C" int printf(const char*, ...);

unsigned long long divisor(unsigned long long a, unsigned long long b) {
    while (b != 0) {
        unsigned long long kept = b;
        b = a % b;
        a = kept;
    }
    return a;
}

int divisor_by_recursion(int a, int b) { return b == 0 ? a : divisor_by_recursion(b, a % b); }

int main() {
    printf("%llu %llu %llu\n", divisor(48, 18), divisor(17, 5), divisor(0, 9));
    printf("%llu\n", divisor(1000000007ULL * 6, 1000000007ULL * 15));
    int differences = 0;
    for (int a = 1; a < 60; ++a) {
        for (int b = 1; b < 60; ++b) {
            differences += static_cast<int>(divisor(a, b)) != divisor_by_recursion(a, b);
        }
    }
    printf("%d\n", differences);
    return 0;
}
