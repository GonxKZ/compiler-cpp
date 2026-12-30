// Arrays with all their values, with some and with none.
//
// rows: N1-03
// output:
//    1 -2 3 -4
//    10 20 0 0 0
//    0 0 0
//    5 6 7 8 9 10
//    0 1 4
//    0 2 4
//    100 101 -400
//   503

extern "C" int printf(const char*, ...);

void print(const int* values, int count) {
    for (int i = 0; i < count; ++i) {
        printf(" %d", values[i]);
    }
    printf("\n");
}

int main() {
    int all[4] = {1, -2, 3, -4};
    int some[5] = {10, 20};
    int none[3] = {};
    int counted[] = {5, 6, 7, 8, 9, 10};
    print(all, 4);
    print(some, 5);
    print(none, 3);
    print(counted, sizeof(counted) / sizeof(counted[0]));

    int later[3];
    for (int i = 0; i < 3; ++i) {
        later[i] = i * i;
    }
    print(later, 3);
    later[1] = later[2] + all[later[1]];
    print(later, 3);

    // The values do not have to be constants.
    int base = 100;
    int computed[3] = {base, base + 1, all[3] * base};
    print(computed, 3);
    unsigned char bytes[4] = {250, 251, 252, 253};
    printf("%d\n", bytes[0] + bytes[3]);
    return 0;
}
