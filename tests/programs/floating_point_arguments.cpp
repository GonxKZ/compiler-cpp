// Each argument travels in the register of its position, one for integers or one for decimals.
//
// rows: N2-14, N1-15, N1-16
// output:
//   1 2.5 3 4.5 5.5 6 7.5
//   30.0
//   -1 2.0 -3 4.0 -5.0 6 -7.0
//   -4.0
//   0.9844
//   3.00
//   0.50
//   0.50 1 1.50 2 1.00

extern "C" int printf(const char*, ...);

double mix(int a, double b, long long c, float d, double e, int f, float g) {
    printf("%d %.1f %lld %.1f %.1f %d %.1f\n", a, b, c, d, e, f, g);
    return a + b + c + d + e + f + g;
}

float halves(float a, float b, float c, float d, float e, float f) {
    return a / 2 + b / 4 + c / 8 + d / 16 + e / 32 + f / 64;
}

double average(const double* values, int count) {
    double total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

float to_float(double value) { return static_cast<float>(value); }

int main() {
    printf("%.1f\n", mix(1, 2.5, 3, 4.5f, 5.5, 6, 7.5f));
    printf("%.1f\n", mix(-1, 2, -3, 4, -5, 6, -7));
    printf("%.4f\n", halves(1, 1, 1, 1, 1, 1));
    double values[4] = {1.5, 2.5, 3.5, 4.5};
    printf("%.2f\n", average(values, 4));
    printf("%.2f\n", to_float(0.75) + to_float(-0.25));
    // A float becomes a double when it goes through the ...
    float single = 0.5f;
    printf("%.2f %d %.2f %d %.2f\n", single, 1, single * 3, 2, 1.0);
    return 0;
}
