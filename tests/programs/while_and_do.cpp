// The two loops that only have a condition: before each pass and after it.
//
// rows: N1-19
// output:
//   0 8 111
//   once
//   5
//    1 3 4
//   0

extern "C" int printf(const char*, ...);

int steps_to_one(int n) {
    int steps = 0;
    while (n != 1) {
        n = n % 2 == 0 ? n / 2 : 3 * n + 1;
        ++steps;
    }
    return steps;
}

int main() {
    printf("%d %d %d\n", steps_to_one(1), steps_to_one(6), steps_to_one(27));

    int n = 0;
    while (n > 0) {
        printf("it never gets here\n");
    }
    do {
        printf("once\n");
    } while (n > 0);

    int digits = 0;
    int value = 90210;
    do {
        ++digits;
        value /= 10;
    } while (value != 0);
    printf("%d\n", digits);

    // In a do, continue goes to the condition.
    int i = 0;
    do {
        ++i;
        if (i == 2) {
            continue;
        }
        printf(" %d", i);
    } while (i < 4);
    printf("\n");

    while (true) {
        if (--i == 0) {
            break;
        }
    }
    printf("%d\n", i);
    return 0;
}
