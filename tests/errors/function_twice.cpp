// The same function has two bodies.
//
// error: 7:5

int one() { return 1; }

int one() { return 1; }

int main() { return one(); }
