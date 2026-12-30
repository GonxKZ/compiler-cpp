// A function gets a pointer to the first element, so it changes the array of who calls it.
//
// rows: N1-03, N1-14
// output:
//   5 12
//   68 24
//   44
//   0 0 4 6
//   15

extern "C" int printf(const char*, ...);

void fill(int values[], int count, int value) {
    for (int i = 0; i < count; ++i) {
        values[i] = value + i;
    }
}

int sum(const int values[4], int count) {
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total;
}

void clear_row(int table[][3], int row) {
    for (int column = 0; column < 3; ++column) {
        table[row][column] = 0;
    }
}

int main() {
    int values[8] = {};
    fill(values, 8, 5);
    printf("%d %d\n", values[0], values[7]);
    printf("%d %d\n", sum(values, 8), sum(values + 2, 3));
    fill(&values[6], 2, -1);
    printf("%d\n", sum(values, 8));

    int table[2][3] = {{1, 2, 3}, {4, 5, 6}};
    clear_row(table, 0);
    printf("%d %d %d %d\n", table[0][0], table[0][2], table[1][0], table[1][2]);
    printf("%d\n", sum(table[1], 3));
    return 0;
}
