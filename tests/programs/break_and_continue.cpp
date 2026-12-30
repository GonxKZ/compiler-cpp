// break and continue only affect the loop that is closest to them.
//
// rows: N1-19
// output:
//    00 10 20 22
//   2
//    3:-1 6:-2 9:-1

extern "C" int printf(const char*, ...);

int main() {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (j == 1) {
                continue;
            }
            if (j > i) {
                break;
            }
            printf(" %d%d", i, j);
        }
        if (i == 2) {
            break;
        }
    }
    printf("\n");

    int found = -1;
    int values[6] = {4, 8, 15, 16, 23, 42};
    for (int i = 0; i < 6; ++i) {
        if (values[i] % 5 != 0) continue;
        found = i;
        break;
    }
    printf("%d\n", found);

    int i = 0;
    while (i < 10) {
        ++i;
        if (i % 3 != 0) {
            continue;
        }
        int j = i;
        while (true) {
            j -= 2;
            if (j < 0) {
                break;
            }
        }
        printf(" %d:%d", i, j);
    }
    printf("\n");
    return 0;
}
