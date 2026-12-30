// The conversions that do not compute anything: they look at the same bytes in another way.
//
// rows: N1-12, N1-02, N1-04
// output:
//   44 33 22 11
//   ff223344
//   5 1
//   0
//   20 20
//   11
//   20

extern "C" int printf(const char*, ...);

int length(const char* text) {
    // Nobody writes in the text, but this function needs a pointer that could.
    char* p = const_cast<char*>(text);
    while (*p) {
        ++p;
    }
    return static_cast<int>(p - text);
}

int main() {
    unsigned int value = 0x11223344;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
    printf("%x %x %x %x\n", bytes[0], bytes[1], bytes[2], bytes[3]);
    bytes[3] = 0xFF;
    printf("%x\n", value);

    unsigned long long address = reinterpret_cast<unsigned long long>(&value);
    unsigned int* again = reinterpret_cast<unsigned int*>(address);
    *again = 5;
    printf("%u %d\n", value, again == &value);
    // The address of an int can be divided by 4.
    printf("%llu\n", address % 4);

    int number = 10;
    const int* reader = &number;
    *const_cast<int*>(reader) = 20;
    printf("%d %d\n", number, *reader);
    printf("%d\n", length("eleven char"));

    unsigned char* from_c = (unsigned char*)&number;
    printf("%d\n", from_c[0]);
    return 0;
}
