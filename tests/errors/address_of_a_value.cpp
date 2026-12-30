// The result of a sum has no address.
//
// error: 7:20

int main() {
    int value = 5;
    int* pointer = &(value + 1);
    return *pointer;
}
