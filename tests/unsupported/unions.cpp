// Two members in the same place.
//
// unsupported: 5 uniones

union Value {
    int number;
    char* text;
};

int main() {
    Value value;
    value.number = 5;
    return value.number;
}
