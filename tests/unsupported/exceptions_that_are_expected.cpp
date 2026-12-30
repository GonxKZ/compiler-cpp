// A block that expects an error, although this one has none.
//
// unsupported: 7 excepciones

int main() {
    int result = 0;
    try {
        result = 5;
    } catch (...) {
        result = 1;
    }
    return result;
}
