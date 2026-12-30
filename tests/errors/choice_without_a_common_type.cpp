// The two values of ?: have nothing in common.
//
// error: 8:28

int main() {
    int value = 5;
    int* pointer = &value;
    int result = value > 3 ? pointer : value;
    return result;
}
