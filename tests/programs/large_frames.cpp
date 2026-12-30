// A function with many kilobytes of local variables has to ask Windows for each page in order.
//
// rows: N1-17, N1-03, N1-14
// output:
//   3
//   60024
//   40

extern "C" int printf(const char*, ...);

int one_page() {
    char bytes[4096];
    bytes[0] = 1;
    bytes[4095] = 2;
    return bytes[0] + bytes[4095];
}

int many_pages(int depth) {
    int values[10000];
    for (int i = 0; i < 10000; ++i) {
        values[i] = i + depth;
    }
    int below = depth == 0 ? 0 : many_pages(depth - 1);
    return values[0] + values[9999] + below;
}

int arguments(int a, int b, int c, int d, int e, int f) {
    int values[3000];
    values[2999] = a + b + c + d;
    values[0] = e * f;
    return values[2999] + values[0];
}

int main() {
    printf("%d\n", one_page());
    printf("%d\n", many_pages(5));
    printf("%d\n", arguments(1, 2, 3, 4, 5, 6));
    return 0;
}
