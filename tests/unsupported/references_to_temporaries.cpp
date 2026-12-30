// A reference that only takes values that nobody else has.
//
// unsupported: 5 referencias a temporales

int take(int&& value) { return value + 1; }

int main() { return take(5); }
