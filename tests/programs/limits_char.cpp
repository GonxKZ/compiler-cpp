// The smallest and the largest value of the types of one byte, and what comes after each one.
//
// rows: N1-01, N1-12
// output:
//   127 -128 127 255
//   -128 127 -128 0
//   -56 1

extern "C" int printf(const char*, ...);

int main() {
    char plain = 127;
    signed char low = -128;
    signed char high = 127;
    unsigned char top = 255;
    printf("%d %d %d %d\n", plain, low, high, top);

    // The sums are done with int, so none overflows. What changes is storing them.
    plain = plain + 1;
    low = low - 1;
    high = high + 1;
    top = top + 1;
    printf("%d %d %d %d\n", plain, low, high, top);

    // In Windows, char has a sign.
    plain = 200;
    printf("%d %d\n", plain, plain < 0);
    return 0;
}
