// Only one of the groups between #if and #endif is compiled.
//
// rows: N1-22, N1-21
// output:
//   1 yes
//   2 no
//   3 three
//   4 only outer
//   5 yes
//   6 yes

extern "C" int printf(const char*, ...);

#define DEFINED
#define THREE 3

int main() {
#ifdef DEFINED
    printf("1 yes\n");
#else
    printf("1 no\n");
#endif

#ifndef DEFINED
    printf("2 yes\n");
#else
    printf("2 no\n");
#endif

#if THREE == 1
    printf("3 one\n");
#elif THREE == 2
    printf("3 two\n");
#elif THREE == 3
    printf("3 three\n");
#elif THREE == 3
    printf("3 again\n");
#else
    printf("3 another\n");
#endif

#if 1
#if 0
    printf("4 outer and inner\n");
#else
    printf("4 only outer\n");
#endif
#else
#if 1
    printf("4 only inner\n");
#endif
#endif

#if defined(DEFINED) && !defined(NOT_DEFINED) && defined THREE
    printf("5 yes\n");
#endif

#if 0
#elif 1
    printf("6 yes\n");
#else
#error this group is not read
#endif
    return 0;
}
