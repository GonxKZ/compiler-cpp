// Whatever is not zero becomes true, and true is 1.
//
// rows: N1-01, N1-05, N1-12
// output:
//   1 0 2
//   0 1 1
//   1
//   1
//   1 0
//   1 -1

extern "C" int printf(const char*, ...);

bool from_int(int value) { return value; }

int main() {
    bool yes = true;
    bool no = false;
    printf("%d %d %d\n", yes, no, yes + yes);

    printf("%d %d %d\n", from_int(0), from_int(1), from_int(-7));
    // 256 is zero in its first byte, and 1 << 32, in its first four.
    printf("%d\n", from_int(256));
    long long wide = 4294967296LL;
    bool from_wide = wide;
    printf("%d\n", from_wide);

    int value = 5;
    int* pointer = &value;
    bool from_pointer = pointer;
    pointer = nullptr;
    bool from_null = pointer;
    printf("%d %d\n", from_pointer, from_null);

    yes = 'a';
    printf("%d %d\n", yes, -yes);
    return 0;
}
