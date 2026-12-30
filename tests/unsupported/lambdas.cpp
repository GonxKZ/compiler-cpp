// A function without a name, written where it is used.
//
// unsupported: 7 lambdas

int main() {
    int base = 10;
    auto add = [base](int value) { return base + value; };
    return add(5);
}
