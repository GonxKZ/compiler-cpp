// Dividing numbers without a sign whose first bit is 1, which would be negative with one.
//
// rows: N1-06
// output:
//   429496729 5
//   1 2147483647
//   0 2147483648
//   715827882 2
//   1844674407370955161 5
//   1 9223372036854775807
//   9223372 36854775808
//   2147483643

extern "C" int printf(const char*, ...);

int main() {
    unsigned int a = 4294967295u;
    unsigned int b = 2147483648u;
    printf("%u %u\n", a / 10, a % 10);
    printf("%u %u\n", a / b, a % b);
    printf("%u %u\n", b / a, b % a);
    printf("%u %u\n", b / 3, b % 3);

    unsigned long long c = 18446744073709551615ULL;
    unsigned long long d = 9223372036854775808ULL;
    printf("%llu %llu\n", c / 10, c % 10);
    printf("%llu %llu\n", c / d, c % d);
    printf("%llu %llu\n", d / 1000000000000ULL, d % 1000000000000ULL);

    // The int becomes unsigned, so this is not -5.
    int ten = -10;
    unsigned int two = 2;
    printf("%u\n", ten / two);
    return 0;
}
