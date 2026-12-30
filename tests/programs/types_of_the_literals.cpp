// The type of a number is the first one of a list where it fits, and a hexadecimal one can also
// be unsigned.
//
// rows: N1-05, N1-01
// output:
//   4 8
//   4 4
//   4 8
//   4 8
//   4 8
//   1 0
//   1 0
//   1 0
//   0 1

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d\n", static_cast<int>(sizeof(2147483647)), static_cast<int>(sizeof(2147483648)));
    printf("%d %d\n", static_cast<int>(sizeof(0x7FFFFFFF)), static_cast<int>(sizeof(0x80000000)));
    printf("%d %d\n", static_cast<int>(sizeof(0xFFFFFFFF)), static_cast<int>(sizeof(0x100000000)));
    printf("%d %d\n", static_cast<int>(sizeof(1L)), static_cast<int>(sizeof(1LL)));
    printf("%d %d\n", static_cast<int>(sizeof(1u)), static_cast<int>(sizeof(4294967296u)));

    // The first one is a long long, so it stays negative. The second is an unsigned int.
    printf("%d %d\n", -2147483648 < 0, -0x80000000 < 0);
    printf("%d %d\n", -1 < 2147483648, -1 < 0x80000000);
    printf("%d %d\n", 0xFFFFFFFF == -1, 0xFFFFFFFF == -1LL);
    printf("%d %d\n", 4294967295 + 1 == 0, 0xFFFFFFFF + 1 == 0);
    return 0;
}
