// The semicolon ends the if, and the else is left alone.
//
// error: 11:5

// clang-format off
int main() {
    int value = 5;
    if (value > 3)
        ;
        value = 1;
    else
        value = 2;
    return value;
}
