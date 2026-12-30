// The method of Newton for square roots, and the area under a curve by thin rectangles.
//
// rows: N2-14, N1-19
// output:
//   1.414214 0.500000 1000.000000
//   0.000000
//   8.999998
//   2.7182818285

extern "C" int printf(const char*, ...);

double absolute(double value) { return value < 0 ? -value : value; }

double square_root(double value) {
    if (value <= 0) {
        return 0;
    }
    double guess = value > 1 ? value : 1;
    while (absolute(guess * guess - value) > value * 1e-15) {
        double next = (guess + value / guess) / 2;
        if (next == guess) {
            break;
        }
        guess = next;
    }
    return guess;
}

double area(double from, double to, int steps) {
    double width = (to - from) / steps;
    double total = 0;
    for (int i = 0; i < steps; ++i) {
        double x = from + (i + 0.5) * width;
        total += x * x * width;
    }
    return total;
}

int main() {
    printf("%.6f %.6f %.6f\n", square_root(2), square_root(0.25), square_root(1e6));
    printf("%.6f\n", square_root(-1));
    printf("%.6f\n", area(0, 3, 1000));

    double e = 1;
    double term = 1;
    for (int i = 1; i < 20; ++i) {
        term /= i;
        e += term;
    }
    printf("%.10f\n", e);
    return 0;
}
