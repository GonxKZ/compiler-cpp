// The ways to write a pointer that points to nothing and to ask whether it does.
//
// rows: N1-02, N1-09
// output:
//   3 -1
//   1 1 1
//   3
//   1 0 0
//   3

extern "C" int printf(const char*, ...);

int read_or(const int* pointer, int otherwise) {
    if (pointer) {
        return *pointer;
    }
    return otherwise;
}

int count_until_null(const char** names) {
    int count = 0;
    while (names[count] != nullptr) {
        ++count;
    }
    return count;
}

int main() {
    int value = 3;
    printf("%d %d\n", read_or(&value, -1), read_or(nullptr, -1));
    int* zero = 0;
    printf("%d %d %d\n", zero == nullptr, zero == 0, !zero);

    const char* names[] = {"a", "b", "c", nullptr};
    printf("%d\n", count_until_null(names));

    // An array of pointers with fewer values than places ends with null ones.
    int* places[4] = {&value};
    printf("%d %d %d\n", places[0] != nullptr, places[1] != nullptr, places[3] != nullptr);
    zero = &value;
    printf("%d\n", zero ? *zero : 0);
    return 0;
}
