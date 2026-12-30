// extern "C" also works for the functions and the variables of the program itself.
//
// rows: N1-16, N1-18
// output:
//   21

extern "C" int printf(const char*, ...);

extern "C" int twice(int value) { return value * 2; }

extern "C" {
int total = 0;

int add(int value);

int add(int value) {
    total += value;
    return total;
}
}

int plain(int value) { return twice(value) + 1; }

int main() {
    add(twice(5));
    add(plain(5));
    printf("%d\n", total);
    return 0;
}
