// In C, a name can only be of one function.
//
// error: 6:16

extern "C" int twice(int value);
extern "C" int twice(const char* text);

int main() { return 0; }
