// References to pointers, to elements and to whole arrays, and functions that return one.
//
// rows: N2-05, N1-02, N1-03
// output:
//   2 32 30 4
//   68
//   5 0
//   32
//   33 2

extern "C" int printf(const char*, ...);

int values[4] = {1, 2, 3, 4};

int& at(int position) { return values[position]; }

int& larger(int& a, int& b) { return a > b ? a : b; }

void advance(const int*& pointer) { ++pointer; }

int sum(const int (&list)[4]) {
    int total = 0;
    for (int i = 0; i < static_cast<int>(sizeof(list) / sizeof(list[0])); ++i) {
        total += list[i];
    }
    return total;
}

int main() {
    at(2) = 30;
    ++at(0);
    at(1) += at(2);
    printf("%d %d %d %d\n", values[0], values[1], values[2], values[3]);
    printf("%d\n", sum(values));

    int a = 5;
    int b = 9;
    larger(a, b) = 0;
    printf("%d %d\n", a, b);

    const int* p = values;
    advance(p);
    printf("%d\n", *p);
    int table[2][2] = {{1, 2}, {3, 4}};
    int (&row)[2] = table[1];
    row[0] = 33;
    const int& corner = table[1][0];
    printf("%d %d\n", corner, static_cast<int>(&at(3) - &at(1)));
    return 0;
}
