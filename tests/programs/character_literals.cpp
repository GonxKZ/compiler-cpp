// The characters and the ways to write the ones that cannot be typed.
//
// rows: N1-05
// output:
//   97 90 48
//   10 9 13 0
//   7 8 12 11
//   92 39 34 34
//   65 65 7
//   -1 -128
//   by7
//   1
//   1 Q

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d %d\n", 'a', 'Z', '0');
    printf("%d %d %d %d\n", '\n', '\t', '\r', '\0');
    printf("%d %d %d %d\n", '\a', '\b', '\f', '\v');
    printf("%d %d %d %d\n", '\\', '\'', '\"', '"');
    printf("%d %d %d\n", '\x41', '\101', '\7');
    // A char has a sign, so this one is negative.
    printf("%d %d\n", '\xFF', '\200');
    printf("%c%c%c\n", 'a' + 1, 'z' - 1, '0' + 7);
    printf("%d\n", static_cast<int>(sizeof('a')));

    char letter = 'q';
    bool is_lower = letter >= 'a' && letter <= 'z';
    printf("%d %c\n", is_lower, letter - 'a' + 'A');
    return 0;
}
