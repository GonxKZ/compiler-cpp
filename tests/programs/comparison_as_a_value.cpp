// The result of a comparison is a value: it can be added, stored and compared again.
//
// rows: N1-08, N1-01
// output:
//   -1 0 1
//   1 12
//   0
//   1
//   200 100

extern "C" int printf(const char*, ...);

int sign(int x) { return (x > 0) - (x < 0); }

int main() {
    printf("%d %d %d\n", sign(-9), sign(0), sign(9));

    int a = 5;
    int b = 3;
    bool larger = a > b;
    int total = larger + (a != b) + (a == 5) * 10;
    printf("%d %d\n", larger, total);

    // This does not check that they are in order: it compares true with 1.
    int one = 1;
    printf("%d\n", (a > b) > one);
    printf("%d\n", (a > b) == (b < a));

    int values[2] = {100, 200};
    printf("%d %d\n", values[a > b], values[a < b]);
    return 0;
}
