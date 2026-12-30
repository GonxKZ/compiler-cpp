// A static variable of a function keeps its value from one call to the next.
//
// rows: N2-11, N1-14
// output:
//   13 4
//   102 203
//   5 0
//   9
//    a0 b1 c3

extern "C" int printf(const char*, ...);

int next() {
    static int value = 10;
    return ++value;
}

int another_next() {
    static int value;
    value += 2;
    return value;
}

int in_blocks(bool first) {
    if (first) {
        static int count = 100;
        return ++count;
    }
    static int count = 200;
    return ++count;
}

int* shared_buffer() {
    static int buffer[1000];
    return buffer;
}

int depth(int n) {
    static int calls = 0;
    ++calls;
    return n == 0 ? calls : depth(n - 1);
}

int main() {
    next();
    next();
    another_next();
    printf("%d %d\n", next(), another_next());
    in_blocks(true);
    in_blocks(false);
    in_blocks(false);
    printf("%d %d\n", in_blocks(true), in_blocks(false));

    shared_buffer()[999] = 5;
    printf("%d %d\n", shared_buffer()[999], shared_buffer()[0]);
    depth(3);
    printf("%d\n", depth(4));

    for (int i = 0; i < 3; ++i) {
        static const char* const NAMES[3] = {"a", "b", "c"};
        static int total = 0;
        total += i;
        printf(" %s%d", NAMES[i], total);
    }
    printf("\n");
    return 0;
}
