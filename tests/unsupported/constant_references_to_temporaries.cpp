// A constant reference to the result of a sum, which has to live as long as the reference.
//
// unsupported: 7 referencias a temporales

int main() {
    int value = 5;
    const int& sum = value + 1;
    return sum;
}
