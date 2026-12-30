// The arithmetic without a sign starts again from zero when it goes past the last value.
//
// rows: N1-06
// output:
//   294967299
//   3705032704
//   3410065408
//   4294967293
//   4
//   36
//   11
//   1983905792 16000000000000000000

extern "C" int printf(const char*, ...);

int main() {
    unsigned int small = 3;
    unsigned int large = 4000000000u;
    printf("%u\n", small - large);
    printf("%u\n", large + large);
    printf("%u\n", large * 3);
    printf("%u\n", -small);

    unsigned long long wide = 18446744073709551610ULL;
    printf("%llu\n", wide + 10);
    printf("%llu\n", wide * wide);
    printf("%llu\n", 5 - wide);

    // Two unsigned int multiply with 32 bits even if the result goes to 64.
    unsigned long long cut = large * large;
    unsigned long long whole = static_cast<unsigned long long>(large) * large;
    printf("%llu %llu\n", cut, whole);
    return 0;
}
