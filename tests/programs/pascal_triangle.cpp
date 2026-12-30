// Each number of a row is the sum of two of the row above, computed on the same array.
//
// rows: N1-03, N1-19, N1-16
// output:
//      1
//      1   1
//      1   2   1
//      1   3   3   1
//      1   4   6   4   1
//      1   5  10  10   5   1
//      1   6  15  20  15   6   1
//      1   7  21  35  35  21   7   1
//      1   8  28  56  70  56  28   8   1
//      1   9  36  84 126 126  84  36   9   1

extern "C" int printf(const char*, ...);

int main() {
    int row[10] = {1};
    for (int size = 1; size <= 10; ++size) {
        for (int i = 0; i < size; ++i) {
            printf("%4d", row[i]);
        }
        printf("\n");
        for (int i = size < 10 ? size : 9; i > 0; --i) {
            row[i] += row[i - 1];
        }
    }
    return 0;
}
