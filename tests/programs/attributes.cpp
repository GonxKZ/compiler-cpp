// The attributes tell something to the compiler and do not change what the program does.
//
// rows: N2-13, N2-07
// output:
//   2 1 -1
//   3

extern "C" int printf(const char*, ...);

[[nodiscard]] int needed() { return 1; }

[[maybe_unused]] static int never_called() { return 2; }

int steps(int from, [[maybe_unused]] int other) {
    int count = 0;
    switch (from) {
        case 2:
            ++count;
            [[fallthrough]];
        case 1:
            ++count;
            break;
        [[unlikely]] default:
            count = -1;
    }
    return count;
}

int main() {
    [[maybe_unused]] int unused = 5;
    if (needed() == 1) [[likely]] {
        printf("%d %d %d\n", steps(2, 0), steps(1, 0), steps(9, 0));
    } else [[unlikely]] {
        printf("it never gets here\n");
    }
    int i = 0;
    while (i < 3) [[likely]] {
        ++i;
    }
    printf("%d\n", i);
    return 0;
}
