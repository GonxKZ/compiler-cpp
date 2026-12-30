// A function that returns nothing cannot give a value to a variable.
//
// error: 8:9

void nothing() {}

int main() {
    int value = nothing();
    return value;
}
