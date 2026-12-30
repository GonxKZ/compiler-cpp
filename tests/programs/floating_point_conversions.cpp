// From numbers with decimals to integers, which cuts them, and back.
//
// rows: N2-14, N1-12
// output:
//   3.99: 3 3 3.99
//   -3.99: -3 -3 -3.99
//   0.50: 0 0 0.50
//   -0.50: 0 0 -0.50
//   1000000.75: 1000000 1000000 1000000.75
//   -7.0 4000000000.0 9007199254740991.0
//   1
//   4000000000 10000000000000000000 200
//   3.00 3.50 3.50
//   12
//   1 0
//   16777216.0 0.3333333433
//   2147483648.0

extern "C" int printf(const char*, ...);

void convert(double value) {
    printf("%.2f: %d %lld %.2f\n", value, static_cast<int>(value), static_cast<long long>(value),
           static_cast<double>(static_cast<float>(value)));
}

int main() {
    convert(3.99);
    convert(-3.99);
    convert(0.5);
    convert(-0.5);
    convert(1000000.75);

    double from_int = -7;
    double from_unsigned = 4000000000u;
    double from_wide = 9007199254740991LL;
    printf("%.1f %.1f %.1f\n", from_int, from_unsigned, from_wide);
    // The nearest double is 2 to the power of 64. msvcrt.dll does not write all its digits.
    unsigned long long top = 18446744073709551615ULL;
    printf("%d\n", static_cast<double>(top) == 4294967296.0 * 4294967296.0);

    unsigned int as_unsigned = static_cast<unsigned int>(4000000000.5);
    unsigned long long as_wide = static_cast<unsigned long long>(1e19);
    unsigned char as_byte = static_cast<unsigned char>(200.9);
    printf("%u %llu %d\n", as_unsigned, as_wide, as_byte);

    // The int becomes a double before the operation, or after it.
    printf("%.2f %.2f %.2f\n", 7 / 2 * 1.0, 7 * 1.0 / 2, 7 / 2.0);
    int total = 10;
    total *= 1.25;
    total += 0.9;
    printf("%d\n", total);
    bool some = 0.001;
    bool none = 0.0;
    printf("%d %d\n", some, none);

    float rounded = 16777217;
    float narrow = static_cast<float>(1.0 / 3);
    printf("%.1f %.10f\n", rounded, narrow);
    float from_top_of_int = static_cast<float>(2147483647);
    printf("%.1f\n", from_top_of_int);
    return 0;
}
