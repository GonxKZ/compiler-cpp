// auto gives a variable the type of its first value.
//
// rows: N2-09, N2-05
// output:
//   4 8 1 4 8
//   1
//   20 8
//   7 8 10 30
//   0 1 text

extern "C" int printf(const char*, ...);

int main() {
    auto a = 5;
    auto b = 5000000000;
    auto c = 'x';
    auto d = 5u;
    auto e = a + b;
    printf("%d %d %d %d %d\n", static_cast<int>(sizeof(a)), static_cast<int>(sizeof(b)),
           static_cast<int>(sizeof(c)), static_cast<int>(sizeof(d)), static_cast<int>(sizeof(e)));
    printf("%d\n", d - 6 > 0);

    int values[3] = {1, 2, 3};
    auto p = values;
    ++p;
    *p = 20;
    printf("%d %d\n", values[1], static_cast<int>(sizeof(p)));
    auto* q = &values[2];
    *q = 30;

    // Without &, it is a copy, and it is not const although the original is.
    const int fixed = 7;
    auto copy = fixed;
    ++copy;
    auto& other = values[0];
    other = 10;
    const auto& reader = values[2];
    printf("%d %d %d %d\n", fixed, copy, values[0], reader);

    for (auto i = 0; i < 2; ++i) {
        printf("%d ", i);
    }
    auto text = "text";
    printf("%s\n", text);
    return 0;
}
