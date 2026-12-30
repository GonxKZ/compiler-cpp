// Two parameters with the same name.
//
// error: 5:20

int add(int a, int a) { return a; }

int main() { return add(1, 2); }
