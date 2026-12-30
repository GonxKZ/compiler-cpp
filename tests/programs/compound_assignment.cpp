// The ten assignments that also operate.
//
// rows: N1-10, N1-06, N1-07
// output:
//   107
//   -93
//   279
//   69
//   19
//   608
//   152
//   159
//   156
//   99
//   18446744073709551615
//   6148914691236517205
//   5

extern "C" int printf(const char*, ...);

int main() {
    int a = 100;
    a += 7;
    printf("%d\n", a);
    a -= 200;
    printf("%d\n", a);
    a *= -3;
    printf("%d\n", a);
    a /= 4;
    printf("%d\n", a);
    a %= 50;
    printf("%d\n", a);
    a <<= 5;
    printf("%d\n", a);
    a >>= 2;
    printf("%d\n", a);
    a |= 0x0F;
    printf("%d\n", a);
    a &= 0xFC;
    printf("%d\n", a);
    a ^= 0xFF;
    printf("%d\n", a);

    unsigned long long b = 1;
    b -= 2;
    printf("%llu\n", b);
    b /= 3;
    printf("%llu\n", b);
    b >>= 60;
    printf("%llu\n", b);
    return 0;
}
