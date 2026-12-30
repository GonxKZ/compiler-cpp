// A volatile variable is read and written each time that the program says so.
//
// rows: N1-04
// output:
//   10
//   4
//   5 10
//   2

extern "C" int printf(const char*, ...);

volatile int counter = 0;

void count(volatile int* target, int times) {
    for (int i = 0; i < times; ++i) {
        *target = *target + 1;
    }
}

int main() {
    count(&counter, 10);
    printf("%d\n", counter);

    volatile unsigned char byte = 250;
    for (int i = 0; i < 10; ++i) {
        byte = byte + 1;
    }
    printf("%d\n", byte);

    const volatile int both = 5;
    int copy = both;
    printf("%d %d\n", copy, both * 2);

    int plain = 1;
    volatile int* watched = &plain;
    *watched = 2;
    printf("%d\n", *watched);
    return 0;
}
