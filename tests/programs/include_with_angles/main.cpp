// A file between angles is looked for in the folders of -I, in the order in which they are written.
//
// rows: N1-20
// options: -I first -I second
// output:
//   1 20 10 3

#include <both.h>
#include <only_second.h>

// With quotes, the folder of this file goes before the ones of -I, but this file is not there.
#include "only_first.h"
#include "own.h"

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d %d %d\n", BOTH, ONLY_SECOND, ONLY_FIRST, OWN);
    return 0;
}
