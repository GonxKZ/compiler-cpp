// Comparing values of different sizes first makes them the same size, with the sign or without.
//
// rows: N1-08, N1-12
// output:
//   0
//   1
//   0 1
//   0 1
//   1
//   1 0
//   1 1

extern "C" int printf(const char*, ...);

int main() {
    char minus = -1;
    unsigned char top = 255;
    printf("%d\n", minus == top);
    printf("%d\n", minus == static_cast<char>(top));

    unsigned short short_top = 65535;
    int minus_one = -1;
    printf("%d %d\n", short_top == minus_one, short_top > minus_one);

    long long wide = -1;
    unsigned int int_top = 4294967295u;
    printf("%d %d\n", wide == int_top, wide < int_top);

    unsigned long long widest = 18446744073709551615ULL;
    printf("%d\n", widest == static_cast<unsigned long long>(minus));

    bool yes = true;
    printf("%d %d\n", yes == 1, yes == 2);
    printf("%d %d\n", 'a' < 'b', 'a' == 97);
    return 0;
}
