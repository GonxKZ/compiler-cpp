// The operands of && and || and ! are only zero or not zero, whatever their type is.
//
// rows: N1-09, N1-12
// output:
//   1 0
//   1 7
//   0 1 1
//   0 1
//   0 1
//   1 0 1
//   none
//   1

extern "C" int printf(const char*, ...);

int main() {
    int five = 5;
    int two = 2;
    // These numbers have no bit in common.
    printf("%d %d\n", five && two, five & two);
    printf("%d %d\n", five || two, five | two);
    printf("%d %d %d\n", !five, !!five, !0);

    long long high_part = 4294967296LL;
    printf("%d %d\n", !high_part, high_part && true);
    unsigned char byte = 0x80;
    printf("%d %d\n", !byte, byte && byte);

    int* none = nullptr;
    int* some = &five;
    printf("%d %d %d\n", !none, !some, none || some);
    if (!none) {
        printf("none\n");
    }
    printf("%d\n", static_cast<int>(sizeof(!high_part)));
    return 0;
}
