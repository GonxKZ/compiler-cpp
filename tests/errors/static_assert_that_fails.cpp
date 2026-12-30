// What the program says is not true.
//
// error: 6:15

static_assert(sizeof(int) == 4, "this one is true");
static_assert(sizeof(long) == 8, "this is only true on Linux");

int main() { return 0; }
