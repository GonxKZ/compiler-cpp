// A function cannot be written inside another one.
//
// error: 6:26

int main() {
    int twice(int value) { return value * 2; }
    return 0;
}
