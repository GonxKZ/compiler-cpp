// A structure does not become a number, even with a single member.
//
// error: 11:19

struct Number {
    int value;
};

int main() {
    Number number = {5};
    return number + 1;
}
