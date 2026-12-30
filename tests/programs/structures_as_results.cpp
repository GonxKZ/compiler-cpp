// A small structure comes back in a register. For a large one, who calls gives the place.
//
// rows: N2-16, N2-15, N2-17, N2-05
// output:
//   2 1 2
//   cde
//   102334155 1
//   55

extern "C" int printf(const char*, ...);

struct Pair {
    int a, b;
};

struct Three {
    char a, b, c;
};

struct Matrix {
    int cells[2][2];
};

Pair swap(Pair pair) {
    Pair result = {pair.b, pair.a};
    return result;
}

Three next(Three letters) {
    ++letters.a;
    ++letters.b;
    ++letters.c;
    return letters;
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    Matrix result = {};
    for (int row = 0; row < 2; ++row) {
        for (int column = 0; column < 2; ++column) {
            for (int k = 0; k < 2; ++k) {
                result.cells[row][column] += a.cells[row][k] * b.cells[k][column];
            }
        }
    }
    return result;
}

Matrix power(Matrix base, int exponent) {
    Matrix result = {{{1, 0}, {0, 1}}};
    while (true) {
        if (exponent % 2 == 1) {
            result = multiply(result, base);
        }
        exponent /= 2;
        if (exponent == 0) {
            return result;
        }
        base = multiply(base, base);
    }
}

int main() {
    Pair pair = {1, 2};
    pair = swap(pair);
    printf("%d %d %d\n", pair.a, pair.b, swap(swap(pair)).a);
    Three letters = next(next({'a', 'b', 'c'}));
    printf("%c%c%c\n", letters.a, letters.b, letters.c);

    // The powers of this one have the numbers of Fibonacci.
    Matrix step = {{{1, 1}, {1, 0}}};
    Matrix result = power(step, 40);
    printf("%d %d\n", result.cells[0][1], step.cells[0][0]);
    printf("%d\n", power(step, 10).cells[0][1]);
    return 0;
}
