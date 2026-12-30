// a += b is done with the type that a and b have in common, and only then cut to the type of a.
//
// rows: N1-10, N1-12
// output:
//   44
//   184
//   195
//   -128
//   1431655762
//   705032694
//   -10
//   -13
//   0
//   1

extern "C" int printf(const char*, ...);

int main() {
    unsigned char byte = 200;
    byte += 100;
    printf("%d\n", byte);
    byte *= 10;
    printf("%d\n", byte);
    byte /= -3;
    printf("%d\n", byte);

    signed char small = 127;
    small += 1;
    printf("%d\n", small);

    int number = -10;
    number /= 3u;
    printf("%d\n", number);
    number = -10;
    number += 5000000000LL;
    printf("%d\n", number);

    long long wide = 5;
    wide *= -2;
    printf("%lld\n", wide);
    unsigned int three = 3;
    wide -= three;
    printf("%lld\n", wide);

    bool flag = true;
    flag &= 2;
    printf("%d\n", flag);
    flag |= 4;
    printf("%d\n", flag);
    return 0;
}
