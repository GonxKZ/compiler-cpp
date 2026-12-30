// Between braces, a number has to fit in the type of its variable.
//
// error: 6:24

int main() {
    unsigned char byte{300};
    return byte;
}
