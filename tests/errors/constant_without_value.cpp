// A const variable without a value could never have one.
//
// error: 6:15

int main() {
    const int limit;
    return 0;
}
