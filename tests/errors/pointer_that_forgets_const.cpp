// Through this pointer, somebody could change the constant.
//
// error: 7:10

int main() {
    const int limit = 10;
    int* pointer = &limit;
    return *pointer;
}
