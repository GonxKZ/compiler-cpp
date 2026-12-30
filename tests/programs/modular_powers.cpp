// A product with a remainder over and over, where a mistake with 64 bits would be seen at once.
//
// rows: N1-06, N1-14
// output:
//   976371285
//   1 1
//   345405171

extern "C" int printf(const char*, ...);

unsigned long long power(unsigned long long base, unsigned long long exponent,
                         unsigned long long modulus) {
    unsigned long long result = 1;
    base %= modulus;
    while (exponent > 0) {
        if (exponent & 1) {
            result = result * base % modulus;
        }
        base = base * base % modulus;
        exponent >>= 1;
    }
    return result;
}

int main() {
    const unsigned long long PRIME = 1000000007;
    printf("%llu\n", power(2, 100, PRIME));
    // With a prime, this always gives 1.
    printf("%llu %llu\n", power(3, PRIME - 1, PRIME), power(123456789, PRIME - 1, PRIME));
    unsigned long long total = 0;
    for (unsigned long long i = 1; i <= 50; ++i) {
        total = (total + power(i, i, PRIME)) % PRIME;
    }
    printf("%llu\n", total);
    return 0;
}
