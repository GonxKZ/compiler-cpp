// The ways to write a number with decimals.
//
// rows: N2-14
// output:
//   1.500 0.500 2.000
//   1000.000 0.015 20.000 1000.500
//   3.000 4.000
//   4 8 4
//   0 1
//   3.141593
//   9007199254740992 1000000000000000
//   1

extern "C" int printf(const char*, ...);

int main() {
    printf("%.3f %.3f %.3f\n", 1.5, .5, 2.);
    printf("%.3f %.3f %.3f %.3f\n", 1e3, 1.5E-2, 2e+1, 1'000.5);
    printf("%.3f %.3f\n", 0x1.8p1, 0x10p-2);
    printf("%d %d %d\n", static_cast<int>(sizeof(1.0f)), static_cast<int>(sizeof(1.0)),
           static_cast<int>(sizeof(1.F)));
    // This number does not have an exact float, so the two are not the same.
    printf("%d %d\n", 0.1f == 0.1, 0.5f == 0.5);
    printf("%.6f\n", 3.14159265358979323846);
    printf("%.0f %.0f\n", 9007199254740992.0, 1e15);
    printf("%d\n", 4.9e-324 > 0);
    return 0;
}
