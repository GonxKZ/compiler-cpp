// An array of two dimensions is stored by rows.
//
// rows: N1-03
// output:
//   58 64 139 154
//   1 0 0 0
//   2 3 0 0
//   0 0 0 0
//   3 4
//   4 3
//   3
//   60

extern "C" int printf(const char*, ...);

void multiply(int a[2][3], int b[3][2], int result[2][2]) {
    for (int row = 0; row < 2; ++row) {
        for (int column = 0; column < 2; ++column) {
            result[row][column] = 0;
            for (int k = 0; k < 3; ++k) {
                result[row][column] += a[row][k] * b[k][column];
            }
        }
    }
}

int main() {
    int a[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int b[3][2] = {{7, 8}, {9, 10}, {11, 12}};
    int c[2][2];
    multiply(a, b, c);
    printf("%d %d %d %d\n", c[0][0], c[0][1], c[1][0], c[1][1]);

    int partial[3][4] = {{1}, {2, 3}};
    for (int row = 0; row < 3; ++row) {
        printf("%d %d %d %d\n", partial[row][0], partial[row][1], partial[row][2], partial[row][3]);
    }
    // Without the inner braces, the values fill one row after another.
    int flat[2][2] = {1, 2, 3, 4};
    printf("%d %d\n", flat[1][0], flat[1][1]);

    int (*row)[3] = a;
    ++row;
    printf("%d %d\n", (*row)[0], row[-1][2]);
    printf("%d\n", static_cast<int>(&a[1][0] - &a[0][0]));
    int* inside = a[1];
    inside[2] = 60;
    printf("%d\n", a[1][2]);
    return 0;
}
