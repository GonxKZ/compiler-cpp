// The size of each type, which is part of the agreement with the rest of Windows.
//
// rows: N1-01, N1-02, N1-03, N1-11
// output:
//   bool 1
//   char 1 1 1
//   short 2 2
//   int 4 4
//   long 4 4
//   long long 8 8
//   pointers 8 8 8
//   arrays 14 120

extern "C" int printf(const char*, ...);

int main() {
    printf("bool %d\n", static_cast<int>(sizeof(bool)));
    printf("char %d %d %d\n", static_cast<int>(sizeof(char)), static_cast<int>(sizeof(signed char)),
           static_cast<int>(sizeof(unsigned char)));
    printf("short %d %d\n", static_cast<int>(sizeof(short)),
           static_cast<int>(sizeof(unsigned short)));
    printf("int %d %d\n", static_cast<int>(sizeof(int)), static_cast<int>(sizeof(unsigned int)));
    printf("long %d %d\n", static_cast<int>(sizeof(long)), static_cast<int>(sizeof(unsigned long)));
    printf("long long %d %d\n", static_cast<int>(sizeof(long long)),
           static_cast<int>(sizeof(unsigned long long)));
    printf("pointers %d %d %d\n", static_cast<int>(sizeof(char*)), static_cast<int>(sizeof(int**)),
           static_cast<int>(sizeof(void*)));
    printf("arrays %d %d\n", static_cast<int>(sizeof(short[7])),
           static_cast<int>(sizeof(long long[3][5])));
    return 0;
}
