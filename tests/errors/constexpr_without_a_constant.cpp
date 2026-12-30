// The value of a constexpr variable has to be known when the program is compiled.
//
// error: 7:19

int main() {
    int value = 5;
    constexpr int twice = value * 2;
    return twice;
}
