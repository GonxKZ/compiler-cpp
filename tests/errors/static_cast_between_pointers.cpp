// static_cast does not look at the same bytes in another way.
//
// error: 7:19

int main() {
    int value = 5;
    char* bytes = static_cast<char*>(&value);
    return bytes[0];
}
