// What const protects: the variable, what the pointer points to, or both.
//
// rows: N1-04, N1-03
// output:
//   sizes 4 9
//   1
//   2
//   30 37
//   30
//   3
//   9

extern "C" int printf(const char*, ...);

const int SIZE = 4;
const int DOUBLE_SIZE = SIZE * 2;
const char* const TITLE = "sizes";

int sum(const int* values, const int count) {
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total;
}

int main() {
    int values[SIZE] = {1, 2, 3, 4};
    int more[DOUBLE_SIZE + 1] = {};
    printf("%s %d %d\n", TITLE, static_cast<int>(sizeof(values) / sizeof(int)),
           static_cast<int>(sizeof(more) / sizeof(int)));

    const int* reader = values;
    printf("%d\n", *reader);
    ++reader;
    printf("%d\n", *reader);

    int* const fixed = &values[2];
    *fixed = 30;
    printf("%d %d\n", values[2], sum(values, SIZE));

    const int* const both = fixed;
    printf("%d\n", *both);
    const int from_a_call = sum(values, 2);
    printf("%d\n", from_a_call);

    const int LOCAL_SIZE = 3;
    int last[LOCAL_SIZE] = {7, 8, 9};
    printf("%d\n", last[LOCAL_SIZE - 1]);
    return 0;
}
