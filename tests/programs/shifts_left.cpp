// Shifting to the left by every kind of distance.
//
// rows: N1-07
// output:
//   0: 3 1
//   5: 96 32
//   10: 3072 1024
//   15: 98304 32768
//   20: 3145728 1048576
//   25: 100663296 33554432
//   30: 3221225472 1073741824
//   -2147483648
//   -48 1073741824
//   4294967296 9223372036854775808 3298534883328
//   4
//   16

extern "C" int printf(const char*, ...);

int main() {
    for (int distance = 0; distance < 32; distance += 5) {
        printf("%d: %u %d\n", distance, 3u << distance, 1 << distance);
    }
    // Since C++20, the result with a sign is the one of the same bits without it.
    int one = 1;
    printf("%d\n", one << 31);
    int minus = -3;
    printf("%d %d\n", minus << 4, minus << 30);

    unsigned long long wide = 1;
    long long three = 3;
    printf("%llu %llu %lld\n", wide << 32, wide << 63, three << 40);

    // The type is the one of the left side, whatever the distance is.
    long long distance = 4;
    printf("%d\n", static_cast<int>(sizeof(one << distance)));
    printf("%d\n", one << distance);
    return 0;
}
