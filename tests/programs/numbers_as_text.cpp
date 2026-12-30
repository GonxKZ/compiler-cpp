// From a number to its text in any base, and back.
//
// rows: N1-06, N1-05, N1-02, N1-19
// output:
//   11111111
//   -ff
//   0
//   -9223372036854775808
//   -1000000000000000000000000000000000000000000000000000000000000000
//   fr5hugnf
//   -255 5
//   1

extern "C" int printf(const char*, ...);

char* write_number(long long value, int base, char* end) {
    unsigned long long rest = value < 0 ? 0 - static_cast<unsigned long long>(value) : value;
    *--end = '\0';
    do {
        *--end = "0123456789abcdefghijklmnopqrstuvwxyz"[rest % base];
        rest /= base;
    } while (rest != 0);
    if (value < 0) {
        *--end = '-';
    }
    return end;
}

long long read_number(const char* text, int base) {
    bool negative = *text == '-';
    if (negative) {
        ++text;
    }
    unsigned long long value = 0;
    for (; *text; ++text) {
        int digit = *text <= '9' ? *text - '0' : *text - 'a' + 10;
        value = value * base + digit;
    }
    return static_cast<long long>(negative ? 0 - value : value);
}

int main() {
    char buffer[70];
    char* end = buffer + sizeof(buffer);
    long long low = -9223372036854775807LL - 1;
    printf("%s\n", write_number(255, 2, end));
    printf("%s\n", write_number(-255, 16, end));
    printf("%s\n", write_number(0, 10, end));
    printf("%s\n", write_number(low, 10, end));
    printf("%s\n", write_number(low, 2, end));
    printf("%s\n", write_number(1234567890123, 36, end));
    printf("%lld %lld\n", read_number("-ff", 16), read_number("101", 2));
    printf("%d\n", read_number(write_number(low, 7, end), 7) == low);
    return 0;
}
