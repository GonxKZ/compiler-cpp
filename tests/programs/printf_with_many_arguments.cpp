// The functions of C with ... take any number of arguments, of any size.
//
// rows: N1-16, N1-15
// output:
//   nothing
//   1 2 3 4 5 6 7 8 9 10
//   21
//   c -300 -5000000000 18446744073709551615 text ff 4000000000
//   1 2 3 4 5 6
//   [   42] [42   ] [00042] [+42]
//   [   ab] [ab   ] [ab]
//   [    42]

extern "C" int printf(const char*, ...);

int main() {
    printf("nothing\n");
    int written = printf("%d %d %d %d %d %d %d %d %d %d\n", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
    printf("%d\n", written);

    char letter = 'c';
    short small = -300;
    long long wide = -5000000000LL;
    unsigned long long widest = 18446744073709551615ULL;
    printf("%c %d %lld %llu %s %x %u\n", letter, small, wide, widest, "text", 255, 4000000000u);
    printf("%d %lld %d %lld %d %lld\n", 1, 2LL, 3, 4LL, 5, 6LL);

    printf("[%5d] [%-5d] [%05d] [%+d]\n", 42, 42, 42, 42);
    printf("[%5s] [%-5s] [%.2s]\n", "ab", "ab", "abcdef");
    printf("[%*d]\n", 6, 42);
    return 0;
}
