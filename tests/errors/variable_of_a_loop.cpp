// The variable of a for ends with the loop.
//
// error: 10:20

int main() {
    int total = 0;
    for (int i = 0; i < 3; ++i) {
        total += i;
    }
    return total + i;
}
