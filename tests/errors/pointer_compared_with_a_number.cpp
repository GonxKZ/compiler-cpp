// Zero is the only number that can be compared with a pointer.
//
// error: 8:20

int main() {
    int value = 5;
    int* pointer = &value;
    return pointer == 5;
}
