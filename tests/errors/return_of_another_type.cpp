// The function returns a pointer, and 5 is not one.
//
// error: 5:25

int* address() { return 5; }

int main() { return address() == nullptr; }
