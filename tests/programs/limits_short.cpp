// The smallest and the largest value of short and unsigned short, and what comes after each.
//
// rows: N1-01, N1-12
// output:
//   -32768 32767 65535
//   -32769 32768 65536
//   32767 -32768 0
//   32768 -32768

extern "C" int printf(const char*, ...);

int main() {
    short low = -32768;
    short high = 32767;
    unsigned short top = 65535;
    printf("%d %d %d\n", low, high, top);

    printf("%d %d %d\n", low - 1, high + 1, top + 1);
    low = low - 1;
    high = high + 1;
    top = top + 1;
    printf("%d %d %d\n", low, high, top);

    unsigned short middle = 0x8000;
    short same_bits = middle;
    printf("%d %d\n", middle, same_bits);
    return 0;
}
