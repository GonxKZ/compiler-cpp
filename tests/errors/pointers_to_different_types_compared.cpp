// They can never point to the same thing.
//
// error: 10:14

int main() {
    int value = 5;
    char letter = 'a';
    int* a = &value;
    char* b = &letter;
    return a == b;
}
