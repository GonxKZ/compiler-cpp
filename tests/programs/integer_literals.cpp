// The four bases, the suffixes and the separators of the numbers.
//
// rows: N1-05
// output:
//   42 42 42 42
//   0 0 0
//   1000000 65535 240
//   4294967295 4294967295
//   123 4294967295
//   9223372036854775807 18446744073709551615
//   1 18446744073709551615
//   abcdef abcdef A
//   15

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d %d %d\n", 42, 0x2A, 052, 0b101010);
    printf("%d %d %d\n", 0, 00, 0x0);
    printf("%d %d %d\n", 1'000'000, 0xFF'FF, 0b1111'0000);
    printf("%u %u\n", 4294967295u, 0xFFFFFFFFU);
    printf("%ld %lu\n", 123L, 0xFFFFFFFFUL);
    printf("%lld %llu\n", 9'223'372'036'854'775'807LL, 0xFFFF'FFFF'FFFF'FFFFULL);
    printf("%llu %llu\n", 1llu, 01777777777777777777777uLL);
    printf("%x %x %X\n", 0xabcdef, 0XABCDEF, 0B1010);

    int digits[017] = {};
    printf("%d\n", static_cast<int>(sizeof(digits) / sizeof(int)));
    return 0;
}
