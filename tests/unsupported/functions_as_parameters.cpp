// A function that receives another one.
//
// unsupported: 5 punteros a función

int apply(int (*function)(int), int value) { return function(value); }

int twice(int value) { return value * 2; }

int main() { return apply(twice, 5); }
