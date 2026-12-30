// A parameter that has a value if the call does not give it.
//
// unsupported: 5 argumentos por defecto

int power(int base, int exponent = 2) {
    int result = 1;
    for (int i = 0; i < exponent; ++i) {
        result *= base;
    }
    return result;
}

int main() { return power(5) + power(2, 3); }
