// In the stack each argument takes 8 bytes, but only the ones of its type mean something.
//
// rows: N1-15, N1-01, N1-12
// output:
//   -1 -2 -3 -4 -5 250 -7 65000 1 -10 4000000000 -12
//   4000065207
//   120 22136 305419896 305419896 120 120 22136 22136 1 305419896 305419896 305419896
//   1527166249

extern "C" int printf(const char*, ...);

long long mixed(char a, short b, int c, long long d, signed char e, unsigned char f, short g,
                unsigned short h, bool i, long j, unsigned int k, long long l) {
    printf("%d %d %d %lld %d %d %d %d %d %ld %u %lld\n", a, b, c, d, e, f, g, h, i, j, k, l);
    return a + b + c + d + e + f + g + h + i + j + k + l;
}

int main() {
    printf("%lld\n", mixed(-1, -2, -3, -4, -5, 250, -7, 65000, true, -10, 4000000000u, -12));
    // These values do not fit in the parameters.
    int wide = 0x12345678;
    printf("%lld\n", mixed(static_cast<char>(wide), static_cast<short>(wide), wide, wide,
                           static_cast<signed char>(wide), static_cast<unsigned char>(wide),
                           static_cast<short>(wide), static_cast<unsigned short>(wide), wide, wide,
                           wide, wide));
    return 0;
}
