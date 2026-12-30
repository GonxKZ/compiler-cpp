// Two variables with the same name in the same block.
//
// error: 7:9

int main() {
    int value = 5;
    int value = 6;
    return value;
}
