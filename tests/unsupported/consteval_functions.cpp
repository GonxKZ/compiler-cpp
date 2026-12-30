// A function that only the compiler can call.
//
// unsupported: 5 funciones constexpr

consteval int square(int value) { return value * value; }

int main() { return square(6); }
