// Only const_cast can take const away.
//
// error: 7:19

int main() {
    const int value = 5;
    char* bytes = reinterpret_cast<char*>(&value);
    return bytes[0];
}
