// Not even the preprocessor can divide by zero.
//
// error: 6:8

#define LIMIT 0
#if 10 / LIMIT > 1
int value = 1;
#endif

int main() { return 0; }
