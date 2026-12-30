// A macro can be removed and defined again, and one that names itself is replaced only once.
//
// rows: N1-21, N1-22
// output:
//   1 2 3 2
//   101
//   100
//   4 5
//   it is not defined

extern "C" int printf(const char*, ...);

#define VALUE 1
const int first = VALUE;
#undef VALUE
#define VALUE 2
const int second = VALUE;
#undef VALUE
#undef NEVER_DEFINED

const int VALUE = 3;

// To define it again with the same text is not an error.
#define SAME (1 + 1)
#define SAME (1 + 1)

int counter = 100;
#define counter counter + 1

// Each of these two comes back to its own name, and there it stops.
#define even odd
#define odd even
int even = 4;
int odd = 5;

int main() {
    printf("%d %d %d %d\n", first, second, VALUE, SAME);
    printf("%d\n", counter);
#undef counter
    printf("%d\n", counter);
    printf("%d %d\n", even, odd);
#ifdef VALUE
    printf("it is still defined\n");
#else
    printf("it is not defined\n");
#endif
    return 0;
}
