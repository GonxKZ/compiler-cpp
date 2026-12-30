// In a group that is not compiled, only the directives that open and close groups matter.
//
// rows: N1-22
// output:
//   1

// clang-format off

extern "C" int printf(const char*, ...);

#if 0
This is not C++ at all: @ $ ` int int int
#error nobody sees this
#include "there_is_no_such_file.h"
#unknown directive
#if whatever this ( is
#elif
#else
#endif
#ifdef
#endif
#define SKIPPED 1
/* A comment can hide an
#endif
that does not count. */
"and so can a text #endif"
#endif

#if 1
int value = 1;
#elif this is not ( read
int value = 2;
#endif

int main() {
#ifdef SKIPPED
    printf("the skipped group has been read\n");
#endif
    printf("%d\n", value);
    return 0;
}
