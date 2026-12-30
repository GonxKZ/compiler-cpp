// Asking for the type of a value while the program runs.
//
// unsupported: 11 información de tipos

namespace std {
struct type_info;
}

int main() {
    int value = 5;
    return &typeid(value) == &typeid(int);
}
