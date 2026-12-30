// The texts, with characters that cannot be typed and with pieces that are written separately.
//
// rows: N1-05
// output:
//   a	b\c"d'e
//   one two three
//    65 66 67 65 50 0
//    97 0 98 0
//    0
//   100%
//   100%
//   e w
//   5
//   second

// clang-format off

extern "C" int printf(const char*, ...);

void print_codes(const char* text, int count) {
    for (int i = 0; i < count; ++i) {
        printf(" %d", text[i]);
    }
    printf("\n");
}

int main() {
    printf("a\tb\\c\"d\'e\n");
    printf("one "
           "two "
           "three\n");
    // A hexadecimal code takes all the digits that follow it, so the text has to be cut.
    print_codes("\x41\x42" "C\1012", 6);
    print_codes("a\0b", sizeof("a\0b"));
    print_codes("", 1);
    printf("%s\n", "100%");
    printf("100%%\n");
    printf("%c %c\n", "hello"[1], *"world");
    printf("%d\n", static_cast<int>(sizeof("ab" "cd")));
    const char* text = "first" "second";
    printf("%s\n", text + 5);
    return 0;
}
