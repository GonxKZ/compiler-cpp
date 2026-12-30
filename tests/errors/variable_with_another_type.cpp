// A global variable is declared twice, each time with a type.
//
// error: 6:11

extern int value;
long long value = 5;

int main() { return 0; }
