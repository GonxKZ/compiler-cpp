// The third type with decimals, which in Windows is the same as double.
//
// unsupported: 5 long double

long double half(long double value) { return value / 2; }

int main() { return half(3.0L) > 1; }
