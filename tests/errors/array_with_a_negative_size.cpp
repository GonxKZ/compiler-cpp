// An array cannot have fewer than zero elements.
//
// error: 7:16

int main() {
    const int SIZE = 2;
    int values[SIZE - 3];
    return 0;
}
