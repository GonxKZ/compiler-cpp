// How a macro that comes out of another one is replaced. The first ones are the example that the
// C++ standard has for it.
//
// rows: N2-01
// output:
//   f(2*(y+1))+f(2*(f(2*(z[0]))))%f(2*(0))+t(1)
//   f(2*(2+(3,4)-0,1))|f(2*(0,1))^m(0,1)
//   inti[]={1,23,4,5,}
//   12
//   7
//   ADD_ONE(1)
//   ADD_ONE(1)

// clang-format off

extern "C" int printf(const char*, ...);

#define x 3
#define f(a) f(x * (a))
#undef x
#define x 2
#define g f
#define z z[0]
#define m(a) a(w)
#define w 0, 1
#define t(a) a
#define p() int
#define q(x) x
#define r(x, y) x##y
#define str(...) #__VA_ARGS__
#define text(...) str(__VA_ARGS__)

// The compilers do not agree on where the spaces are.
void print_without_spaces(const char* letters) {
    for (; *letters; ++letters) {
        if (*letters != ' ') {
            printf("%c", *letters);
        }
    }
    printf("\n");
}

void print_example() {
    print_without_spaces(text(f(y + 1) + f(f(z)) % t(t(g)(0) + t)(1)));
    print_without_spaces(text(g(x + (3, 4) - w) | m(f) ^ m(m)));
    print_without_spaces(text(p() i[q()] = {q(1), r(2, 3), r(4, ), r(, 5), r(, )}));
}

#define TWICE(action) \
    do {              \
        action;       \
        action;       \
    } while (false)
#define CALL(macro, argument) macro(argument)
#define ADD_ONE(value) ((value) + 1)
#define EMPTY
#define LATER(macro) macro EMPTY

int main() {
    print_example();
    int count = 0;
    TWICE(count += 5);
    if (count > 5)
        TWICE(++count);
    else
        printf("it never gets here\n");
    printf("%d\n", count);
    printf("%d\n", CALL(ADD_ONE, CALL(ADD_ONE, 5)));
    // LATER leaves only a name. When its parenthesis comes, it is too late to be a call.
    print_without_spaces(text(LATER(ADD_ONE)(1)));
    print_without_spaces(text(CALL(LATER, ADD_ONE)(1)));
    return 0;
}
