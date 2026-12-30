// A switch can only have one default.
//
// error: 8:9

int main() {
    int value = 1;
    switch (value) {
        default:
            return 10;
        default:
            return 20;
    }
}
