// In Windows, long has 32 bits. A compiler for Linux gives it 64 and gets this wrong.
//
// rows: N1-01, N1-06, N1-12
// output:
//   2147483647 -2147483648 4294967295
//   0
//   1
//   1
//   705032704 3589934592

extern "C" int printf(const char*, ...);

int main() {
    long high = 2147483647L;
    long low = -2147483647L - 1;
    unsigned long top = 4294967295UL;
    printf("%ld %ld %lu\n", high, low, top);

    printf("%lu\n", top + 1);
    printf("%lu\n", top * top);
    printf("%d\n", sizeof(high + 0) == sizeof(int));

    long long wide = 5000000000LL;
    long cut = static_cast<long>(wide);
    unsigned long cut_too = static_cast<unsigned long>(-wide);
    printf("%ld %lu\n", cut, cut_too);
    return 0;
}
