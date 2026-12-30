// Two cases with the same value.
//
// error: 10:14

int main() {
    int value = 1;
    switch (value) {
        case 1:
            return 10;
        case 2 - 1:
            return 20;
    }
    return 0;
}
