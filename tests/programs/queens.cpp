// In how many ways eight queens fit on a chess board, going back each time that one does not.
//
// rows: N1-03, N1-09, N1-14
// output:
//    1 0 0 2 10 4 40 92

extern "C" int printf(const char*, ...);

bool is_safe(const int* columns, int row, int column) {
    for (int above = 0; above < row; ++above) {
        int distance = row - above;
        if (columns[above] == column || columns[above] == column - distance ||
            columns[above] == column + distance) {
            return false;
        }
    }
    return true;
}

int place(int* columns, int row, int size) {
    if (row == size) {
        return 1;
    }
    int ways = 0;
    for (int column = 0; column < size; ++column) {
        if (is_safe(columns, row, column)) {
            columns[row] = column;
            ways += place(columns, row + 1, size);
        }
    }
    return ways;
}

int main() {
    int columns[8];
    for (int size = 1; size <= 8; ++size) {
        printf(" %d", place(columns, 0, size));
    }
    printf("\n");
    return 0;
}
