// Without parentheses, which operator goes first and from which side they are grouped.
//
// rows: N1-06, N1-07, N1-08, N1-09, N1-10, N1-11
// output:
//   4 -3 21
//   0 6 6
//   -7 -17
//   48 26
//   0 0 7
//   13 12
//   0 0 0
//   1 0
//   1
//   3
//   3
//   7 7
//   21 14
//   144 8

extern "C" int printf(const char*, ...);

int main() {
    int a = 12;
    int b = 5;
    int c = 3;
    printf("%d %d %d\n", a - b - c, a - b * c, (a - b) * c);
    printf("%d %d %d\n", a / b / c, a / b * c, a % b * c);
    printf("%d %d\n", -a + b, -(a + b));
    printf("%d %d\n", a << 1 + 1, a + 1 << 1);
    printf("%d %d %d\n", a & b == c, (a & b) == c, a & b | c);
    printf("%d %d\n", a | b ^ c & a, ((a | b) ^ c) & a);
    printf("%d %d %d\n", a > b == c > b, a > b > c, !a == c);
    printf("%d %d\n", 1 || 0 && 0, (1 || 0) && 0);
    printf("%d\n", ~a + 1 == -a);
    printf("%d\n", a > b ? c : b ? a : 100);
    printf("%d\n", a < b ? 1 : a < c ? 2 : 3);

    int d;
    int e;
    d = e = a - b;
    printf("%d %d\n", d, e);
    d += e *= 2;
    printf("%d %d\n", d, e);
    int* p = &a;
    printf("%d %d\n", *p * *p, 100 / *p);
    return 0;
}
