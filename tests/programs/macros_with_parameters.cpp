// The arguments of a macro are texts, not values: where the parentheses are matters.
//
// rows: N2-01
// output:
//   16 7
//   9 7
//   2 4
//   1 6
//   3
//   6 36
//   20
//   2 3

// clang-format off

extern "C" int printf(const char*, ...);

#define SQUARE(x) ((x) * (x))
#define BAD_SQUARE(x) x* x
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define FIRST(a, b) a
#define ZERO() 0
#define NOT_A_CALL (5)

int SQUARE_plain = 3;
int main() {
    printf("%d %d\n", SQUARE(3 + 1), BAD_SQUARE(3 + 1));
    printf("%d %d\n", MAX(2, 9), MAX(MAX(1, 7), MAX(3, 5)));
    // The commas inside parentheses do not separate arguments.
    printf("%d %d\n", FIRST((1, 2), 3), FIRST(SQUARE(2), 0));
    printf("%d %d\n", ZERO() + 1, NOT_A_CALL + 1);
    printf("%d\n", SQUARE_plain);

    // Without a parenthesis after it, the name of the macro is only a name.
    int SQUARE = 6;
    printf("%d %d\n", SQUARE, SQUARE(SQUARE));
    printf("%d\n", MAX(
                       10,  // the call can take several lines
                       20));
    int i = 1;
    int larger = MAX(i++, 0);
    printf("%d %d\n", larger, i);
    return 0;
}
