// const_cast only changes const and volatile.
//
// error: 7:19

int main() {
    const int value = 5;
    char* bytes = const_cast<char*>(&value);
    return bytes[0];
}
