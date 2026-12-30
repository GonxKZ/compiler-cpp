// The four operations with float and double.
//
// rows: N2-14
// output:
//   5.000 10.000 -18.750 -3.000
//   -7.500 -2.500 7.500
//   1.7500 1.2500 0.3750 6.0000
//   4.8750
//   5.8750 6.5000
//   16777216.0 16777217.0
//   0
//   1
//   4 8

extern "C" int printf(const char*, ...);

int main() {
    double a = 7.5;
    double b = -2.5;
    printf("%.3f %.3f %.3f %.3f\n", a + b, a - b, a * b, a / b);
    printf("%.3f %.3f %.3f\n", -a, +b, -(-a));

    float c = 1.5f;
    float d = 0.25f;
    printf("%.4f %.4f %.4f %.4f\n", c + d, c - d, c * d, c / d);
    c += 1;
    c *= 4.0f;
    c -= d;
    c /= 2;
    printf("%.4f\n", c);
    ++c;
    a--;
    printf("%.4f %.4f\n", c, a);

    // A float has 24 bits for the number, and a double, 53.
    float small = 16777216.0f;
    double large = 16777216.0;
    printf("%.1f %.1f\n", small + 1.0f, large + 1.0);
    printf("%d\n", 0.1 + 0.2 == 0.3);
    printf("%d\n", 0.5 + 0.25 == 0.75);
    printf("%d %d\n", static_cast<int>(sizeof(c + d)), static_cast<int>(sizeof(c + 1.0)));
    return 0;
}
