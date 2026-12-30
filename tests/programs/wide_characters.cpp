// The types for characters of more than one byte, with the sizes that Windows gives them.
//
// rows: N2-12, N1-05
// output:
//   2 1 2 4
//   97 97 97 97
//   8364 128512
//   6 8364
//   4: 226 130 172
//   3: d83d de00
//   3: 1f600
//   1 65536
//   0
//   10

extern "C" int printf(const char*, ...);

int length(const wchar_t* text) {
    int count = 0;
    while (text[count] != L'\0') {
        ++count;
    }
    return count;
}

int main() {
    printf("%d %d %d %d\n", static_cast<int>(sizeof(wchar_t)), static_cast<int>(sizeof(char8_t)),
           static_cast<int>(sizeof(char16_t)), static_cast<int>(sizeof(char32_t)));
    printf("%d %d %d %d\n", L'a', u8'a', u'a', static_cast<int>(U'a'));
    printf("%d %d\n", L'\u20AC', static_cast<int>(U'\U0001F600'));

    const wchar_t* text = L"wide \u20AC";
    printf("%d %d\n", length(text), text[5]);
    // The euro takes three bytes in UTF-8, and a face, two units in UTF-16.
    const char8_t bytes[] = u8"\u20AC";
    printf("%d: %d %d %d\n", static_cast<int>(sizeof(bytes)), bytes[0], bytes[1], bytes[2]);
    const char16_t units[] = u"\U0001F600";
    printf("%d: %x %x\n", static_cast<int>(sizeof(units) / sizeof(units[0])), units[0], units[1]);
    const char32_t whole[] = U"a\U0001F600";
    printf("%d: %x\n", static_cast<int>(sizeof(whole) / sizeof(whole[0])),
           static_cast<unsigned int>(whole[1]));

    // None of them has a sign.
    wchar_t top = 0xFFFF;
    printf("%d %d\n", top > 0, top + 1);
    ++top;
    printf("%d\n", top);
    printf("%d\n", static_cast<int>(sizeof(L"ab"
                                           L"cd")));
    return 0;
}
