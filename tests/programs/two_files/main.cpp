// A function and a variable that are in another file, which is compiled on its own.
//
// rows: N2-02, N1-14, N1-18
// output:
//   1
//   12
//   101
//   second 1

#include "counter.h"

extern "C" int printf(const char*, ...);

int main() {
    printf("%d\n", total);
    add(5);
    printf("%d\n", add(6));
    total = 100;
    printf("%d\n", add(1));
    printf("%s %d\n", NAMES[1], *last);
    return 0;
}
