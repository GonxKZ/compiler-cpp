// Products with each combination of signs and with results of more than 32 bits.
//
// rows: N1-06
// output:
//   1522756 -7006652 -7006652 32239684
//   0 1234 -1234
//   2147395600
//   -9000000000 9 9000000000000000000
//   123400000000
//   4294836225
//   18446744065119617025
//   5040

extern "C" int printf(const char*, ...);

int main() {
    int a = 1234;
    int b = -5678;
    printf("%d %d %d %d\n", a * a, a * b, b * a, b * b);
    printf("%d %d %d\n", a * 0, a * 1, a * -1);

    int large = 46340;
    printf("%d\n", large * large);

    long long c = 3000000000LL;
    long long d = -3;
    printf("%lld %lld %lld\n", c * d, d * d, c * c);
    printf("%lld\n", static_cast<long long>(a) * 100000000);

    unsigned int e = 65535;
    printf("%u\n", e * e);
    unsigned long long f = 4294967295ULL;
    printf("%llu\n", f * f);
    printf("%d\n", 2 * 3 * 4 * 5 * 6 * 7);
    return 0;
}
