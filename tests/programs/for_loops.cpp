// The four parts of a for, with some of them missing.
//
// rows: N1-19
// output:
//    0 1 2
//    5 3 1-1
//   4
//    3-9 6-8 9-7
//   4950
//   2187
//    2 1 0

extern "C" int printf(const char*, ...);

int main() {
    for (int i = 0; i < 3; ++i) {
        printf(" %d", i);
    }
    printf("\n");

    int j = 5;
    for (; j > 0; j -= 2) {
        printf(" %d", j);
    }
    printf("%d\n", j);

    for (;;) {
        if (++j > 3) {
            break;
        }
    }
    printf("%d\n", j);

    for (int i = 0, k = 10; i < k;) {
        i += 3;
        --k;
        printf(" %d-%d", i, k);
    }
    printf("\n");

    int total = 0;
    for (int i = 0; i < 100; ++i) total += i;
    printf("%d\n", total);
    for (total = 1; total < 1000; total *= 3);
    printf("%d\n", total);
    for (unsigned int i = 3; i-- > 0;) {
        printf(" %u", i);
    }
    printf("\n");
    return 0;
}
