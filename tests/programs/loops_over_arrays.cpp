// The for that goes through an array gives each element, or the element itself with a reference.
//
// rows: N2-10, N2-05, N2-09
// output:
//   15 5
//    10 30 40
//    1 2 3 4 5 60
//    7000000000 8000000000 90000000003

extern "C" int printf(const char*, ...);

int global[3] = {7, 8, 9};

int main() {
    int values[5] = {1, 2, 3, 4, 5};
    int total = 0;
    for (int value : values) {
        total += value;
        value = 0;
    }
    printf("%d %d\n", total, values[4]);

    for (int& value : values) {
        value *= 10;
    }
    for (const auto& value : values) {
        if (value == 20) {
            continue;
        }
        if (value == 50) {
            break;
        }
        printf(" %d", value);
    }
    printf("\n");

    int table[2][3] = {{1, 2, 3}, {4, 5, 6}};
    for (auto& row : table) {
        for (int cell : row) {
            printf(" %d", cell);
        }
        row[0] = 0;
    }
    printf("%d\n", table[1][0]);

    for (long long wide : global) {
        printf(" %lld", wide * 1000000000);
    }
    // A text also has the zero at its end.
    int count = 0;
    for (char letter : "text") {
        count += letter != 't';
    }
    printf("%d\n", count);
    return 0;
}
