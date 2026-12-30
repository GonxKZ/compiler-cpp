// A small type is shifted as an int, and loses the bits that do not fit when it is stored.
//
// rows: N1-07, N1-12
// output:
//   3088
//   16
//   130
//   65
//   65540
//   4
//   -1
//   40 5

extern "C" int printf(const char*, ...);

int main() {
    unsigned char a = 0xC1;
    printf("%d\n", a << 4);
    unsigned char cut = a << 4;
    printf("%d\n", cut);
    a <<= 1;
    printf("%d\n", a);
    a >>= 1;
    printf("%d\n", a);

    short b = 0x4001;
    printf("%d\n", b << 2);
    b <<= 2;
    printf("%d\n", b);
    b = -32768;
    b >>= 15;
    printf("%d\n", b);

    char distance = 3;
    printf("%d %d\n", 5 << distance, 40 >> distance);
    return 0;
}
