// __has_include asks whether a file exists, and does not read it.
//
// rows: N1-22, N1-20
// options: -I extra
// output:
//   1 1 2 0

#ifdef __has_include
#define KNOWS_THE_QUESTION 1
#endif

#if __has_include("here.h")
#include "here.h"
#endif

#if __has_include(<in_extra.h>) && !__has_include(<not_there.h>)
#include <in_extra.h>
#endif

#if __has_include("not_there.h")
#error this file does not exist
#elif __has_include(<here.h>)
#error between angles, the folder of this file does not count
#else
const int NOT_THERE = 0;
#endif

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d %d %d\n", KNOWS_THE_QUESTION, HERE, IN_EXTRA, NOT_THERE);
    return 0;
}
