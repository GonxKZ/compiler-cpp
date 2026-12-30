// A variable hides the one with the same name of the scope that surrounds it, until its block ends.
//
// rows: N1-17, N1-18
// output:
//   1 2 2 3 4 3 2 1
//   10 11 20 2
//   51 7

extern "C" int printf(const char*, ...);

int value = 1;

int read_global() { return value; }

int parameter(int value) {
    {
        int value = 50;
        value += 1;
        printf("%d ", value);
    }
    return value;
}

int main() {
    printf("%d ", value);
    int value = 2;
    printf("%d ", value);
    {
        printf("%d ", value);
        int value = 3;
        printf("%d ", value);
        {
            int value = 4;
            printf("%d ", value);
        }
        printf("%d ", value);
    }
    printf("%d %d\n", value, read_global());

    for (int value = 10; value < 12; ++value) {
        printf("%d ", value);
    }
    if (int value = 20) {
        printf("%d ", value);
    }
    printf("%d\n", value);
    printf("%d\n", parameter(7));
    return 0;
}
