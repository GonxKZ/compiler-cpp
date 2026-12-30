// An assignment gives back the variable, with the value that it has been able to keep.
//
// rows: N1-10
// output:
//   7 7 7
//   13
//   14
//   44 44
//   -1 3

extern "C" int printf(const char*, ...);

int main() {
    int a;
    int b;
    int c;
    a = b = c = 7;
    printf("%d %d %d\n", a, b, c);

    printf("%d\n", (a = 3) + 10);
    (a += 4) *= 2;
    printf("%d\n", a);

    int wide;
    unsigned char narrow;
    wide = narrow = 300;
    printf("%d %d\n", wide, narrow);

    int remaining = 3;
    int steps = 0;
    while ((remaining = remaining - 1) >= 0) {
        ++steps;
    }
    printf("%d %d\n", remaining, steps);
    return 0;
}
