// Adding to a pointer moves it by whole elements, whatever their size is.
//
// rows: N1-03, N1-02
// output:
//   12 13 14
//   14 13 10
//   12
//   13 13
//   6 -6
//   2
//   24 3
//   75
//   11 14

extern "C" int printf(const char*, ...);

int main() {
    int values[6] = {10, 11, 12, 13, 14, 15};
    int* p = values;
    printf("%d %d %d\n", *(p + 2), p[3], 4 [p]);
    p += 4;
    printf("%d %d %d\n", *p, p[-1], *(p - 4));
    p -= 2;
    printf("%d\n", *p);
    printf("%d %d\n", *(1 + p), *p + 1);

    int* first = &values[0];
    int* end = values + 6;
    printf("%d %d\n", static_cast<int>(end - first), static_cast<int>(first - end));
    printf("%d\n", static_cast<int>(p - first));

    // The same distance in elements is another one in bytes.
    long long wide[4] = {1, 2, 3, 4};
    char* a = reinterpret_cast<char*>(&wide[0]);
    char* b = reinterpret_cast<char*>(&wide[3]);
    printf("%d %d\n", static_cast<int>(b - a), static_cast<int>(&wide[3] - &wide[0]));

    int total = 0;
    for (int* each = first; each != end; ++each) {
        total += *each;
    }
    printf("%d\n", total);

    // The index can be of any type of integer, also negative.
    signed char back = -2;
    unsigned int ahead = 1;
    printf("%d %d\n", (values + 3)[back], (values + 3)[ahead]);
    return 0;
}
