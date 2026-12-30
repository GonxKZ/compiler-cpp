// A function with the name of C gets the address of a structure whose members have several sizes.
//
// rows: N2-15, N2-14, N2-17, N1-16, N1-02
// output:
//   42 3.14 X
//   -42 1.57 Y

extern "C" int printf(const char*, ...);

struct Reading {
    int number;
    double value;
    char letter;
};

extern "C" void print_reading(const Reading* reading) {
    printf("%d %.2f %c\n", reading->number, reading->value, reading->letter);
}

extern "C" void change_reading(Reading* reading) {
    reading->number = -reading->number;
    reading->value /= 2;
    ++reading->letter;
}

int main() {
    Reading reading = {42, 3.14, 'X'};
    print_reading(&reading);
    change_reading(&reading);
    print_reading(&reading);
    return 0;
}
