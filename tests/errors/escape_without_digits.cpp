// After \x there has to be at least one hexadecimal digit.
//
// error: 6:25

int main() {
    const char* text = "\xyz";
    return text[0];
}
