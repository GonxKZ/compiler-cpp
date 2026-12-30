// A text that does not end in its line.
//
// error: 7:24

// clang-format off
int main() {
    const char* text = "it never ends;
    return 0;
}
