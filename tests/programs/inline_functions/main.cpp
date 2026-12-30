// An inline function can be in a header, and then every file that includes it has the same one.
//
// rows: N2-18, N2-02, N2-11
// output:
//   25 36
//   3
//   2

#include "shared.h"

extern "C" int printf(const char*, ...);

int other_square(int value);
int other_count();

inline int only_here(int value) { return value + 1; }

int main() {
    printf("%d %d\n", square(5), other_square(6));
    count();
    other_count();
    // There is a single variable, although two files have the function that uses it.
    printf("%d\n", count());
    printf("%d\n", only_here(1));
    return 0;
}
