// When no function has the exact types, a promotion goes before a conversion, and one conversion
// goes before none.
//
// rows: N2-03, N1-12
// output:
//   int, int, int
//   unsigned int, int, int, long long
//   int*, const int*
//   const void*, bool
//   without the ..., with the ...

extern "C" int printf(const char*, ...);

const char* a(int) { return "int"; }
const char* a(long long) { return "long long"; }

const char* b(unsigned int, int) { return "unsigned int, int"; }
const char* b(int, long long) { return "int, long long"; }

const char* c(int*) { return "int*"; }
const char* c(const int*) { return "const int*"; }

const char* d(const void*) { return "const void*"; }
const char* d(bool) { return "bool"; }

const char* e(int, ...) { return "with the ..."; }
const char* e(int, long long) { return "without the ..."; }

int main() {
    short small = 1;
    unsigned char byte = 1;
    bool flag = true;
    printf("%s, %s, %s\n", a(small), a(byte), a(flag));
    printf("%s, %s\n", b(1u, 1), b(1, 1LL));

    int value = 1;
    const int fixed = 1;
    printf("%s, %s\n", c(&value), c(&fixed));
    printf("%s, %s\n", d(&value), d(1 > 2));
    printf("%s, %s\n", e(1, 2), e(1, "text"));
    return 0;
}
