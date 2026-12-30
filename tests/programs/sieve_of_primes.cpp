// The primes below 1000, crossing out the multiples in a global table.
//
// rows: N1-18, N1-03, N1-19
// output:
//   168 primes, and the last one is 997

extern "C" int printf(const char*, ...);

const int LIMIT = 1000;
bool crossed[LIMIT];

int main() {
    int count = 0;
    int last = 0;
    for (int n = 2; n < LIMIT; ++n) {
        if (crossed[n]) {
            continue;
        }
        ++count;
        last = n;
        for (int multiple = n * n; multiple < LIMIT; multiple += n) {
            crossed[multiple] = true;
        }
    }
    printf("%d primes, and the last one is %d\n", count, last);
    return 0;
}
