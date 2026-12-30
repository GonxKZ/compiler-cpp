// A variable that says which function to call.
//
// unsupported: 8 punteros a función

int twice(int value) { return value * 2; }

int main() {
    int (*function)(int) = twice;
    return function(5);
}
