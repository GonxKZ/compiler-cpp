// The raw text ends with another word, so it does not end.
//
// error: 6:14

// clang-format off
#define TEXT R"end(some text)other"

int main() {
    return 0;
}
