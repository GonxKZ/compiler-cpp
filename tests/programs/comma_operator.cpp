// The comma operator computes both sides, in order, and gives the second one.
//
// rows: N1-11
// output:
//   (1) (2) (3) 3
//   0 10
//   1 8
//   2 6
//   3 4
//   6 9
//   3

extern "C" int printf(const char*, ...);

int say(int value) {
    printf("(%d) ", value);
    return value;
}

int main() {
    int a = (say(1), say(2), say(3));
    printf("%d\n", a);

    int i;
    int j;
    for (i = 0, j = 10; i < j; ++i, j -= 2) {
        printf("%d %d\n", i, j);
    }
    // In a call, the comma between arguments is not an operator, but this one is.
    printf("%d %d\n", (a = 5, a + 1), 9);
    int b = 1;
    b = 2, b = 3;
    printf("%d\n", b);
    return 0;
}
