// A text is not an int.
//
// error: 7:21

int twice(int value) { return value * 2; }

int main() { return twice("two"); }
