// Functions with the same name, which the types or the number of the arguments tell apart.
//
// rows: N2-03, N2-14
// output:
//   int, unsigned int, long, long long
//   char, signed char, unsigned char, bool
//   float, double
//   const char*, char*, const void*
//   int, int, bool
//   1 3 6

extern "C" int printf(const char*, ...);

const char* name(int) { return "int"; }
const char* name(unsigned int) { return "unsigned int"; }
const char* name(long) { return "long"; }
const char* name(long long) { return "long long"; }
const char* name(char) { return "char"; }
const char* name(signed char) { return "signed char"; }
const char* name(unsigned char) { return "unsigned char"; }
const char* name(bool) { return "bool"; }
const char* name(float) { return "float"; }
const char* name(double) { return "double"; }
const char* name(const char*) { return "const char*"; }
const char* name(char*) { return "char*"; }
const char* name(const void*) { return "const void*"; }

int sum(int a) { return a; }
int sum(int a, int b) { return a + b; }
int sum(int a, int b, int c) { return sum(sum(a, b), c); }

int main() {
    unsigned char byte = 1;
    signed char small = 1;
    char text[] = "text";
    int number = 5;
    printf("%s, %s, %s, %s\n", name(1), name(1u), name(1L), name(1LL));
    printf("%s, %s, %s, %s\n", name('a'), name(small), name(byte), name(true));
    printf("%s, %s\n", name(1.5f), name(1.5));
    printf("%s, %s, %s\n", name("text"), name(text), name(&number));
    // The result of an operation with small types is an int.
    printf("%s, %s, %s\n", name(byte + byte), name(+byte), name(1 < 2));
    printf("%d %d %d\n", sum(1), sum(1, 2), sum(1, 2, 3));
    return 0;
}
