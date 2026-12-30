// Between braces, a variable of a larger type could be cut without anybody noticing.
//
// error: 7:34

int main() {
    int wide = 300;
    unsigned char bytes[2] = {1, wide};
    return bytes[1];
}
