// The elements of an array are in order, and so are the pointers to them.
//
// rows: N1-03, N1-08, N1-02
// output:
//   0 1 1 1 0 0
//   1 0 0 1 0 1
//    5 4 3 2 1
//   1 0 1
//   1

extern "C" int printf(const char*, ...);

void reverse(int* first, int* last) {
    while (first < last) {
        int kept = *first;
        *first++ = *last;
        *last-- = kept;
    }
}

int main() {
    int values[5] = {1, 2, 3, 4, 5};
    int* a = &values[1];
    int* b = &values[3];
    printf("%d %d %d %d %d %d\n", a == b, a != b, a < b, a <= b, a > b, a >= b);
    b -= 2;
    printf("%d %d %d %d %d %d\n", a == b, a != b, a < b, a <= b, a > b, a >= b);

    reverse(values, values + 4);
    for (int* p = values; p != values + 5; ++p) {
        printf(" %d", *p);
    }
    printf("\n");

    int* none = nullptr;
    printf("%d %d %d\n", none == nullptr, a == nullptr, nullptr != a);
    void* any = a;
    printf("%d\n", any == a);
    return 0;
}
