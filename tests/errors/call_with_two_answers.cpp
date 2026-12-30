// Each of the two functions is better for one of the arguments.
//
// error: 9:21

int add(int a, long long b) { return a + static_cast<int>(b); }

int add(long long a, int b) { return static_cast<int>(a) + b; }

int main() { return add(1, 2); }
