// ++ also changes the variable.
//
// error: 6:5

int add_one(const int value) {
    ++value;
    return value;
}

int main() { return add_one(1); }
