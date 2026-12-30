// A generator of numbers without a sign that relies on the product being cut to 64 bits.
//
// rows: N1-06, N1-07, N1-18
// output:
//   2440530669 0 1
//    948 967 1033 999 1019 1034
//   6000
//   6769396650709455265

extern "C" int printf(const char*, ...);

unsigned long long state = 42;

unsigned int next() {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<unsigned int>(state >> 32);
}

int main() {
    printf("%u %u %u\n", next(), 0u, 1u);
    int counts[6] = {};
    for (int i = 0; i < 6000; ++i) {
        ++counts[next() % 6];
    }
    int total = 0;
    for (int i = 0; i < 6; ++i) {
        printf(" %d", counts[i]);
        total += counts[i];
    }
    printf("\n%d\n%llu\n", total, state);
    return 0;
}
