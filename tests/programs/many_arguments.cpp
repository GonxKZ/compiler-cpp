// The first four arguments travel in registers and the rest in the stack.
//
// rows: N1-15, N1-14
// output:
//   54321
//   1 2 3 4 5 6 7 8
//   4
//   -1 20 -3 40 -5 60 -7 80
//   216
//   650
//   4999999999988

extern "C" int printf(const char*, ...);

int five(int a, int b, int c, int d, int e) { return a + b * 10 + c * 100 + d * 1000 + e * 10000; }

int eight(int a, int b, int c, int d, int e, int f, int g, int h) {
    printf("%d %d %d %d %d %d %d %d\n", a, b, c, d, e, f, g, h);
    return h - g + f - e + d - c + b - a;
}

long long twelve(long long a, long long b, long long c, long long d, long long e, long long f,
                 long long g, long long h, long long i, long long j, long long k, long long l) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j + 11 * k +
           12 * l;
}

int main() {
    printf("%d\n", five(1, 2, 3, 4, 5));
    printf("%d\n", eight(1, 2, 3, 4, 5, 6, 7, 8));
    printf("%d\n", eight(-1, 20, -3, 40, -5, 60, -7, 80));
    printf("%lld\n", twelve(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12));
    printf("%lld\n", twelve(0, 0, 0, 0, 1000000000000, 0, 0, 0, 0, 0, 0, -1));
    return 0;
}
