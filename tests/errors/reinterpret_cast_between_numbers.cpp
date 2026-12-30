// reinterpret_cast is not for changing a number.
//
// error: 7:17

int main() {
    long long wide = 5;
    int value = reinterpret_cast<int>(wide);
    return value;
}
