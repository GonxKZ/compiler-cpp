// Only zero becomes a pointer on its own.
//
// error: 6:10

int main() {
    int* pointer = 5;
    return *pointer;
}
