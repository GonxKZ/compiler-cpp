// The usual reason to need the short circuit: the left side makes sure that the right one can run.
//
// rows: N1-09, N1-02, N1-19
// output:
//   3 5 after 3 divisions
//   there is no pointer
//   found in 2
//   1 0
//   1 1

extern "C" int printf(const char*, ...);

int divisions = 0;

int divide(int a, int b) {
    ++divisions;
    return a / b;
}

int main() {
    int values[4] = {10, 0, 3, 5};
    for (int i = 0; i < 5; ++i) {
        if (i < 4 && values[i] != 0 && divide(30, values[i]) > 5) {
            printf("%d ", values[i]);
        }
    }
    printf("after %d divisions\n", divisions);

    int* pointer = nullptr;
    if (pointer && *pointer == 1) {
        printf("it never gets here\n");
    }
    if (!pointer || *pointer == 1) {
        printf("there is no pointer\n");
    }

    int i = 0;
    while (i < 4 && values[i] != 3) {
        ++i;
    }
    printf("found in %d\n", i);

    int changed = 0;
    bool result = i == 2 || ++changed;
    printf("%d %d\n", result, changed);
    result = i == 1 || ++changed;
    printf("%d %d\n", result, changed);
    return 0;
}
