// A group of the preprocessor can only have one #else.
//
// error: 9:2

#if 0
int value = 1;
#else
int value = 2;
#else
int value = 3;
#endif

int main() { return value; }
