// The smallest and the largest value of int and unsigned int, reached in several ways.
//
// rows: N1-01, N1-06
// output:
//   2147483647 -2147483648 4294967295
//   2147483646 -2147483647
//   -1
//   -1073741824 1073741823
//   -8 7
//   -2147483647 2147483647
//   0 4294967295
//   2147483648
//   -1

extern "C" int printf(const char*, ...);

int main() {
    int high = 2147483647;
    int low = -2147483647 - 1;
    unsigned int top = 4294967295u;
    printf("%d %d %u\n", high, low, top);

    printf("%d %d\n", high - 1, low + 1);
    printf("%d\n", high + low);
    printf("%d %d\n", low / 2, high / 2);
    printf("%d %d\n", low % 10, high % 10);
    printf("%d %d\n", -high, ~low);

    printf("%u %u\n", top + 1, 0u - 1);
    printf("%u\n", static_cast<unsigned int>(low));
    printf("%d\n", static_cast<int>(top));
    return 0;
}
