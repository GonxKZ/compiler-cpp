// While the arguments of a call are being prepared, another call also uses the stack.
//
// rows: N1-15
// output:
//   119
//   53
//   3661
//    91 76 67 64 67 76

extern "C" int printf(const char*, ...);

int six(int a, int b, int c, int d, int e, int f) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f;
}

int rotate(int times, int a, int b, int c, int d, int e, int f) {
    return times == 0 ? six(a, b, c, d, e, f) : rotate(times - 1, b, c, d, e, f, a);
}

int main() {
    printf("%d\n", six(six(1, 1, 1, 1, 1, 1), six(0, 0, 0, 0, 0, 1), 3, 4, 5, 6));
    printf("%d\n", six(1, 2, 3, 4, six(1, 0, 0, 0, 0, 0), six(1, 1, 0, 0, 0, 0)));
    printf("%d\n", six(1, 2, 3, 4, 5, six(1, 2, 3, 4, 5, six(1, 2, 3, 4, 5, 6))));
    for (int times = 0; times < 6; ++times) {
        printf(" %d", rotate(times, 1, 2, 3, 4, 5, 6));
    }
    printf("\n");
    return 0;
}
