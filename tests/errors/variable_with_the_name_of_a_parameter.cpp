// The parameters and the outer block of the function share the names.
//
// error: 6:9

int twice(int value) {
    int value = 2;
    return value * 2;
}

int main() { return twice(1); }
