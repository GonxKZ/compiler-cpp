// When an operand has a sign and the other does not, which one wins depends on their sizes.
//
// rows: N1-06, N1-08, N1-12
// output:
//   4294967294
//   4294967281
//   0
//   -2
//   1
//   -2
//   1
//   18446744073709551614
//   1
//   4294967294
//   0

extern "C" int printf(const char*, ...);

int main() {
    int minus = -5;
    unsigned int three = 3;
    printf("%u\n", minus + three);
    printf("%u\n", minus * three);
    printf("%d\n", minus < three);

    // A long long can hold every unsigned int, so here the sign stays.
    long long wide = -5;
    printf("%lld\n", wide + three);
    printf("%d\n", wide < three);

    // An unsigned char becomes an int, which can hold every one of its values.
    unsigned char byte = 3;
    printf("%d\n", minus + byte);
    printf("%d\n", minus < byte);

    unsigned long long widest = 3;
    printf("%llu\n", minus + widest);
    printf("%d\n", minus > widest);

    // A long and an unsigned int have the same size in Windows.
    long same_size = -5;
    printf("%lu\n", same_size + three);
    printf("%d\n", same_size < three);
    return 0;
}
