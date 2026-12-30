// Arrays outside the functions, small and large, with values and without them.
//
// rows: N1-18, N1-03
// output:
//   13 2 0
//   0 0
//   199990000
//   4 3
//   zero two
//   13 3 2
//   99
//   abcd ef

extern "C" int printf(const char*, ...);

int primes[] = {2, 3, 5, 7, 11, 13};
int partial[10] = {1, 2};
int large[20000];
const int table[2][3] = {{1, 2, 3}, {4, 5, 6}};
const char* const names[] = {"zero", "one", "two"};
int* const last_prime = &primes[5];
int* places[3] = {&primes[1], primes, &partial[9]};
char texts[2][5] = {"abcd", "ef"};

int main() {
    printf("%d %d %d\n", primes[5], partial[1], partial[9]);
    printf("%d %d\n", large[0], large[19999]);
    for (int i = 0; i < 20000; ++i) {
        large[i] = i;
    }
    long long total = 0;
    for (int i = 0; i < 20000; ++i) {
        total += large[i];
    }
    printf("%lld\n", total);
    printf("%d %d\n", table[1][0], table[0][2]);
    printf("%s %s\n", names[0], names[2]);
    printf("%d %d %d\n", *last_prime, *places[0], *places[1]);
    *places[2] = 99;
    printf("%d\n", partial[9]);
    printf("%s %s\n", texts[0], texts[1]);
    return 0;
}
