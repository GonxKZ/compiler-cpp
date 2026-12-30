// A reference is another name for a variable.
//
// rows: N2-05
// output:
//   10 1
//   2 2
//   50 2
//   50
//   7 3 10
//   51 4

extern "C" int printf(const char*, ...);

void swap(int& a, int& b) {
    int kept = a;
    a = b;
    b = kept;
}

void split(int value, int& tens, int& units) {
    tens = value / 10;
    units = value % 10;
}

int sum(const int& a, const int& b) { return a + b; }

int main() {
    int a = 1;
    int b = 2;
    int& other = a;
    other = 10;
    printf("%d %d\n", a, &other == &a);
    // This does not change what the reference names: it copies the value.
    other = b;
    b = 50;
    printf("%d %d\n", a, other);

    swap(a, b);
    printf("%d %d\n", a, b);
    swap(a, a);
    printf("%d\n", a);
    int tens;
    int units;
    split(73, tens, units);
    printf("%d %d %d\n", tens, units, sum(tens, units));

    int& again = other;
    ++again;
    printf("%d %d\n", a, static_cast<int>(sizeof(again)));
    return 0;
}
