// Shifting to the right copies the sign if there is one, and brings zeros if there is not.
//
// rows: N1-07
// output:
//   0: -2147483648 2147483648
//   6: -33554432 33554432
//   12: -524288 524288
//   18: -8192 8192
//   24: -128 128
//   30: -2 2
//   -1 -4 3
//   -8388608 8388608
//   -1 1
//   -16 16

extern "C" int printf(const char*, ...);

int main() {
    int minus = -2147483647 - 1;
    unsigned int same_bits = 2147483648u;
    for (int distance = 0; distance < 32; distance += 6) {
        printf("%d: %d %u\n", distance, minus >> distance, same_bits >> distance);
    }
    printf("%d %d %d\n", -1 >> 31, -7 >> 1, 7 >> 1);

    long long wide = -9223372036854775807LL - 1;
    unsigned long long wide_bits = 9223372036854775808ULL;
    printf("%lld %llu\n", wide >> 40, wide_bits >> 40);
    printf("%lld %llu\n", wide >> 63, wide_bits >> 63);

    // Before it is shifted, a byte is extended to an int.
    signed char byte = -128;
    unsigned char byte_bits = 128;
    printf("%d %d\n", byte >> 3, byte_bits >> 3);
    return 0;
}
