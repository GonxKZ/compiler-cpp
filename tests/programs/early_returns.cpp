// A function can end from inside its loops.
//
// rows: N1-19, N1-14
// output:
//   5 -1
//    2 3 5 7 11 13 17 19 23 29 31 37
//   1 0

extern "C" int printf(const char*, ...);

int first_repeated(const int* values, int count) {
    for (int i = 0; i < count; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (values[i] == values[j]) {
                return values[i];
            }
        }
    }
    return -1;
}

bool is_prime(int n) {
    if (n < 2) {
        return false;
    }
    // Written as i * i <= n, it overflows with the last numbers.
    for (int i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int values[6] = {5, 3, 8, 3, 5, 8};
    printf("%d %d\n", first_repeated(values, 6), first_repeated(values, 3));
    for (int n = 0; n < 40; ++n) {
        if (is_prime(n)) {
            printf(" %d", n);
        }
    }
    printf("\n%d %d\n", is_prime(2147483647), is_prime(2147483646));
    return 0;
}
