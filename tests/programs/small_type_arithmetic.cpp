// The types smaller than int become int before they operate, and are cut when they are stored.
//
// rows: N1-06, N1-12
// output:
//   300 44 -100
//   128 -128
//   90000 24464
//   65536 131070
//   28 4
//   4

extern "C" int printf(const char*, ...);

int main() {
    unsigned char a = 200;
    unsigned char b = 100;
    int sum = a + b;
    unsigned char cut = a + b;
    printf("%d %d %d\n", sum, cut, b - a);

    signed char c = -128;
    signed char negated = -c;
    printf("%d %d\n", -c, negated);

    short d = 300;
    short product = d * d;
    printf("%d %d\n", d * d, product);

    unsigned short e = 65535;
    printf("%d %d\n", e + 1, e * 2);
    printf("%d %d\n", a / 7, a % 7);
    printf("%d\n", static_cast<int>(sizeof(a + b)));
    return 0;
}
