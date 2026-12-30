// The value of a case has to be known when the program is compiled.
//
// error: 9:14

int main() {
    int value = 1;
    int other = 2;
    switch (value) {
        case other:
            return 10;
    }
    return 0;
}
