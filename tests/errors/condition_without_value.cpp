// The condition of #if lacks an operand.
//
// error: 6:12

#define LIMIT 10
#if LIMIT >
int value = 1;
#endif

int main() { return 0; }
