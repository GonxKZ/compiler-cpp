// A number with a unit after it.
//
// unsupported: 5 literales de usuario

unsigned long long operator""_km(unsigned long long value) { return value * 1000; }

int main() { return 5_km == 5000; }
