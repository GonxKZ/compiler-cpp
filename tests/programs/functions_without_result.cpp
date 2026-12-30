// Functions that return nothing, with and without return, and parameters that nobody names.
//
// rows: N1-14, N1-01
// output:
//    3 4
//   10 5
//   2

extern "C" int printf(const char*, ...);

void print_positive(int value) {
    if (value <= 0) {
        return;
    }
    printf(" %d", value);
}

void nothing(void) {}

void wrap() { return nothing(); }

int ignore_first(int, int second) { return second; }

int change_parameter(int value) {
    value *= 2;
    return value;
}

int main() {
    print_positive(3);
    print_positive(-3);
    print_positive(4);
    printf("\n");
    nothing();
    wrap();
    int value = 5;
    printf("%d %d\n", change_parameter(value), value);
    printf("%d\n", ignore_first(1, 2));
    ignore_first(1, 2);
    return 0;
}
