// An address does not become a number on its own.
//
// error: 7:9

int main() {
    int value = 5;
    int address = &value;
    return address;
}
