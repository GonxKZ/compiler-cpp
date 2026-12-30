// A function for any type, with one of its uses.
//
// unsupported: 5 plantillas

template <typename T>
T larger(T a, T b) {
    return a > b ? a : b;
}

int main() { return larger(2, 5) + larger('a', 'b'); }
