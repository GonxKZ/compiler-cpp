// An address cannot be multiplied.
//
// error: 8:20

int main() {
    int value = 5;
    int* pointer = &value;
    return pointer * 2 != nullptr;
}
