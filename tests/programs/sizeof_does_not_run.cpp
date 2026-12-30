// sizeof needs only the type of an expression: it does not compute it.
//
// rows: N1-11, N1-03, N1-05
// output:
//   4 1
//   8 0
//   40 4
//   10
//   8 8
//   48 16 4
//   5 1
//   1 1
//   12 8

extern "C" int printf(const char*, ...);

int calls = 0;

long long count_call() {
    ++calls;
    return 0;
}

int size_of_parameter(int values[10]) { return static_cast<int>(sizeof(values)); }

int main() {
    int a = 1;
    printf("%d %d\n", static_cast<int>(sizeof(a++)), a);
    printf("%d %d\n", static_cast<int>(sizeof count_call()), calls);

    int values[10] = {};
    printf("%d %d\n", static_cast<int>(sizeof values), static_cast<int>(sizeof values[0]));
    printf("%d\n", static_cast<int>(sizeof(values) / sizeof(values[0])));
    printf("%d %d\n", size_of_parameter(values), static_cast<int>(sizeof(values + 0)));

    int table[3][4] = {};
    printf("%d %d %d\n", static_cast<int>(sizeof(table)), static_cast<int>(sizeof(table[0])),
           static_cast<int>(sizeof(table[0][0])));
    // The zero at the end of the text counts.
    printf("%d %d\n", static_cast<int>(sizeof("four")), static_cast<int>(sizeof("")));
    printf("%d %d\n", static_cast<int>(sizeof('a')), static_cast<int>(sizeof(1 < 2)));

    unsigned long long size = sizeof(int) * 3;
    printf("%llu %d\n", size, static_cast<int>(sizeof(sizeof(int))));
    return 0;
}
