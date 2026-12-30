// The same names in different spaces, and how each one is reached.
//
// rows: N2-04
// output:
//   1 10 100 1000
//   10 20 25
//   111
//   7 1

extern "C" int printf(const char*, ...);

int value = 1;

int twice(int x) { return x * 2; }

namespace first {
int value = 10;

int twice(int x) { return x * 2 + value; }

namespace deep {
int value = 100;

int sum() { return value + first::value + ::value; }
}  // namespace deep
}  // namespace first

namespace second::deep {
int value = 1000;
}

// A space can be opened again, and it sees what it had.
namespace first {
int thrice(int x);
}  // namespace first

int first::thrice(int x) { return x * 3 + value; }

int main() {
    printf("%d %d %d %d\n", value, first::value, first::deep::value, second::deep::value);
    printf("%d %d %d\n", twice(5), first::twice(5), first::thrice(5));
    printf("%d\n", first::deep::sum());
    int value = 7;
    printf("%d %d\n", value, ::value);
    return 0;
}
