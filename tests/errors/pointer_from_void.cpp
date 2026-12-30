// In C++, unlike in C, a void* has to be converted.
//
// error: 8:10

int main() {
    int value = 5;
    void* any = &value;
    int* pointer = any;
    return *pointer;
}
