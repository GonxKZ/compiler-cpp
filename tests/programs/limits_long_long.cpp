// The smallest and the largest value of the types of 64 bits.
//
// rows: N1-01, N1-06
// output:
//   9223372036854775807
//   -9223372036854775808
//   18446744073709551615
//   9223372036854775806
//   -9223372036854775807
//   -1
//   -9223371972 -291172004
//   18446743944 582344007
//   0 1

extern "C" int printf(const char*, ...);

int main() {
    long long high = 9223372036854775807LL;
    long long low = -9223372036854775807LL - 1;
    unsigned long long top = 18446744073709551615ULL;
    printf("%lld\n%lld\n%llu\n", high, low, top);

    printf("%lld\n%lld\n", high - 1, low + 1);
    printf("%lld\n", high + low);
    printf("%lld %lld\n", low / 1000000007, low % 1000000007);
    printf("%llu %llu\n", top / 1000000007, top % 1000000007);
    printf("%llu %llu\n", top + 1, top * top);
    return 0;
}
