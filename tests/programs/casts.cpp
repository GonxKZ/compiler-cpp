// static_cast and the conversion of C, which give the same between numbers.
//
// rows: N1-12
// output:
//   -24 -24
//   232 232
//   1 1
//   1000000000000 1000000000000
//   2147483644
//   2147483644
//   Hi

extern "C" int printf(const char*, ...);

int main() {
    int a = 1000;
    printf("%d %d\n", static_cast<signed char>(a), (signed char)a);
    printf("%d %d\n", static_cast<unsigned char>(a), (unsigned char)a);
    printf("%d %d\n", static_cast<bool>(a), (bool)a);
    printf("%lld %lld\n", static_cast<long long>(a) * a * a * a, (long long)a * a * a * a);

    // The conversion of C goes before the operations.
    int seven = -7;
    printf("%u\n", (unsigned int)seven / 2);
    printf("%d\n", (int)((unsigned int)seven / 2));
    printf("%c%c\n", static_cast<char>(72), (char)105);

    // The result is not used, and it can be said.
    (void)a;
    static_cast<void>(seven);
    return 0;
}
