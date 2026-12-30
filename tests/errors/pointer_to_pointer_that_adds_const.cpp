// If this were valid, a const variable could be changed without any conversion.
//
// error: 8:17

int main() {
    int value = 5;
    int* pointer = &value;
    const int** other = &pointer;
    return **other;
}
