// A function that promises to throw nothing.
//
// unsupported: 5 excepciones

int twice(int value) noexcept { return value * 2; }

int main() { return twice(5); }
