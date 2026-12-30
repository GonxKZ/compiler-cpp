// The minus and the plus of a single operand.
//
// rows: N1-06
// output:
//   -5 5 5
//   8 -2
//   -5000000000 5000000000
//   4294967295
//   18446744073709551615
//   -1
//   1 4

extern "C" int printf(const char*, ...);

int main() {
    int a = 5;
    printf("%d %d %d\n", -a, +a, - -a);
    printf("%d %d\n", 3 - -a, 3 + -a);

    long long b = 5000000000LL;
    printf("%lld %lld\n", -b, -(-b));

    // Without a sign, what comes out is what is missing to reach 2 to the 32.
    unsigned int c = 1;
    printf("%u\n", -c);
    unsigned long long d = 1;
    printf("%llu\n", -d);

    unsigned char e = 1;
    printf("%d\n", -e);
    // The plus turns a char into an int.
    char letter = 'A';
    printf("%d %d\n", static_cast<int>(sizeof(letter)), static_cast<int>(sizeof(+letter)));
    return 0;
}
