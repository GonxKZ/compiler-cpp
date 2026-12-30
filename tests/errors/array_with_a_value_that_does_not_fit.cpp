// Between braces, a value cannot be cut.
//
// error: 6:36

int main() {
    unsigned char bytes[2] = {255, 256};
    return bytes[1];
}
