// A module with some functions of mathematics.
//
// unsupported: 5 módulos

export module math;

export namespace math {

int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }

double power(double base, int exponent) {
    double result = 1.0;
    for (int i = 0; i < exponent; ++i) {
        result *= base;
    }
    return result;
}

}  // namespace math
