// The macro has two parameters.
//
// error: 7:13

#define LARGER(a, b) ((a) > (b) ? (a) : (b))

#if LARGER(1) > 0
int value = 1;
#endif

int main() { return 0; }
