// Comparing numbers with decimals, also the ones that are not a number.
//
// rows: N2-14, N1-08, N1-09
// output:
//   0 1 0 0 1 1
//   1 0 0 1 0 1
//   0 1 0 0 1 1
//   0 1 1 1 0 0
//   0 1 0 0 1 1
//   0 1 0 0 0 0
//   0 1 0 0 0 0
//   1 1
//   1 0 0 1 0 1
//   1 0
//   it is not zero
//   1 1 1
//   0.25 1.00

extern "C" int printf(const char*, ...);

void compare(double a, double b) {
    printf("%d %d %d %d %d %d\n", a == b, a != b, a > b, a >= b, a < b, a <= b);
}

int main() {
    compare(1.5, 2.5);
    compare(2.5, 2.5);
    compare(-1.0, 1.0);

    double huge = 1e308;
    double infinity = huge * 10;
    double nothing = infinity - infinity;
    compare(infinity, huge);
    compare(-infinity, -huge);
    // Every comparison with it is false, except the one for being different.
    compare(nothing, nothing);
    compare(nothing, 1.0);
    printf("%d %d\n", !(nothing < 1.0), nothing != nothing);

    // The two zeros are the same number, although their bits are not.
    double zero = 0.0;
    compare(zero, -zero);
    printf("%d %d\n", 1 / zero > 0, 1 / -zero > 0);

    if (nothing) {
        printf("it is not zero\n");
    }
    printf("%d %d %d\n", !zero, zero || 0.5, 0.1f && true);
    printf("%.2f %.2f\n", 1.5 > 1 ? 0.25 : 1, 1.5f < 1 ? 0.25 : 1);
    return 0;
}
