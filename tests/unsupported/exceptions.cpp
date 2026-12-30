// An error that goes up until somebody expects it.
//
// unsupported: 7 excepciones

int divide(int a, int b) {
    if (b == 0) {
        throw 1;
    }
    return a / b;
}

int main() {
    try {
        return divide(1, 0);
    } catch (int code) {
        return code;
    }
}
