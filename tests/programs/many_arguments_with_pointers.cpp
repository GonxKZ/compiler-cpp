// Pointers and arrays among the arguments that do not fit in the registers.
//
// rows: N1-15, N1-02, N1-03
// output:
//   9 0 8 1 7
//   489

extern "C" int printf(const char*, ...);

void split(int value, int base, int* a, int* b, int* c, int* d, int* e) {
    *e = value % base;
    value /= base;
    *d = value % base;
    value /= base;
    *c = value % base;
    value /= base;
    *b = value % base;
    *a = value / base;
}

int pick(const char* a, const char* b, const char* c, const char* d, const char* e,
         const int positions[]) {
    return a[positions[0]] + b[positions[1]] + c[positions[2]] + d[positions[3]] + e[positions[4]];
}

int main() {
    int digits[5];
    split(90817, 10, &digits[0], &digits[1], &digits[2], &digits[3], &digits[4]);
    printf("%d %d %d %d %d\n", digits[0], digits[1], digits[2], digits[3], digits[4]);
    const int positions[] = {0, 1, 2, 1, 0};
    printf("%d\n", pick("abc", "abc", "abc", "abc", "abc", positions));
    return 0;
}
