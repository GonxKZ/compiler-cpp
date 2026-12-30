// The number does not fit in 64 bits.
//
// error: 6:32

int main() {
    unsigned long long value = 18446744073709551616ULL;
    return value > 0;
}
