// A larger type takes the sign of the one that it comes from, if that one has a sign.
//
// rows: N1-12
// output:
//   -2 254
//   4294967294 254
//   -2 18446744073709551614 254
//   -2 18446744073709551614 4294967294 4294967294
//   4294967294
//   65534

extern "C" int printf(const char*, ...);

int main() {
    signed char minus = -2;
    unsigned char same_bits = 254;

    int a = minus;
    int b = same_bits;
    printf("%d %d\n", a, b);

    unsigned int c = minus;
    unsigned int d = same_bits;
    printf("%u %u\n", c, d);

    long long e = minus;
    unsigned long long f = minus;
    long long g = same_bits;
    printf("%lld %llu %lld\n", e, f, g);

    int minus_int = -2;
    unsigned int int_bits = 4294967294u;
    long long h = minus_int;
    unsigned long long i = minus_int;
    long long j = int_bits;
    unsigned long long k = int_bits;
    printf("%lld %llu %lld %llu\n", h, i, j, k);

    // Two steps: the first one loses the sign, so the second one has none to copy.
    long long l = static_cast<unsigned int>(minus_int);
    printf("%lld\n", l);
    unsigned short m = minus;
    printf("%d\n", m);
    return 0;
}
