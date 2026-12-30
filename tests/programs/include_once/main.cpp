// The two ways to read a file only once, and a file that is read twice on purpose.
//
// rows: N1-20, N1-22, N1-21
// output:
//   3 1 2

// clang-format off

#include "with_pragma.h"
#include "with_pragma.h"
#include "../include_once/with_pragma.h"

#include "with_guard.h"
#include "with_guard.h"

extern "C" int printf(const char*, ...);

int main() {
    int total = 0;
#include "add_one.inc"
#include "add_one.inc"
#include "add_one.inc"
    printf("%d %d %d\n", total, PRAGMA, GUARD);
    return 0;
}
