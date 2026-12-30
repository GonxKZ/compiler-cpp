// Variables with a value from the start, given with = or with parentheses, and without it.
//
// rows: N1-17
// output:
//   5 6 11 22 21
//   10 1 2
//   z text
//    0 1 2

extern "C" int printf(const char*, ...);

int main() {
    int a = 5;
    int b(6);
    int c = a + b, d(c * 2), e;
    e = d - 1;
    printf("%d %d %d %d %d\n", a, b, c, d, e);

    int x = 1, *p = &x, list[2] = {x, x + 1};
    *p = 10;
    printf("%d %d %d\n", x, list[0], list[1]);
    char letter('z');
    const char* text("text");
    printf("%c %s\n", letter, text);

    // Each pass of the loop has its own variable.
    for (int i = 0; i < 3; ++i) {
        int fresh = 0;
        fresh += i;
        printf(" %d", fresh);
    }
    printf("\n");
    return 0;
}
