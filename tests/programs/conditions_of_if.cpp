// The arithmetic that #if knows, which is always done with 64 bits.
//
// rows: N1-22, N1-05
// output:
//   arithmetic
//   bits
//   comparisons
//   an unknown name is zero
//   characters
//   64 bits
//   without a sign, -1 is the largest number
//   nothing more than what is needed
//   other literals

extern "C" int printf(const char*, ...);

#define A 6
#define B (A * 7)

int main() {
#if A + B * 2 == 90 && B / A == 7 && B % 5 == 2 && B - A > 30
    printf("arithmetic\n");
#endif
#if (A << 4 | 1) == 97 && (~A & 0xF) == 9 && (A ^ 5) == 3 && A >> 1 == 3
    printf("bits\n");
#endif
#if A < B && A <= 6 && B > A && B >= 42 && A != B && !(A == B)
    printf("comparisons\n");
#endif
#if NOT_DEFINED == 0 && !NOT_DEFINED
    printf("an unknown name is zero\n");
#endif
#if 'a' == 97 && '\n' == 10 && '0' < '9'
    printf("characters\n");
#endif
#if 0x7FFFFFFF + 1 > 0 && 2147483647 * 2 == 4294967294
    printf("64 bits\n");
#endif
#if 0u < -1 && -1 < 0
    printf("without a sign, -1 is the largest number\n");
#endif
#if (A > 5 ? 10 : 20) == 10 && (0 && 1 / 0) == 0 && (1 || 1 / 0)
    printf("nothing more than what is needed\n");
#endif
#if true && !false && 1'000 == 1000 && 0b11 == 3 && -7 / 2 == -3
    printf("other literals\n");
#endif
    return 0;
}
