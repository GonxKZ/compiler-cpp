// After an error, the compiler goes on and finds the ones that come later.
//
// error: 8:22
// error: 11:21
// error: 17:11
// error: 21:53

int first() { return missing; }

int second(int value) {
    value = value + ;
    return value;
}

int third() {
    const int limit = 1;
    limit = 2;
    return limit;
}

int main() { return first() + second(1) + third() + absent; }
