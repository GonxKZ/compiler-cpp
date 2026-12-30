// A file between quotes is looked for first in the folder of who includes it.
//
// rows: N1-20
// output:
//   12 80
//   107 7

#include "area.h"
#include "deeper/inner.h"

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d\n", area(3, 4), WIDTH);
    printf("%d %d\n", inner_value(), OUTER);
    return 0;
}

int area(int width, int height) { return width * height; }
