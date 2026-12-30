// The type of the result is written at the end.
//
// unsupported: 5 retorno deducido

auto twice(int value) -> long long { return value * 2LL; }

int main() { return twice(5) == 10; }
