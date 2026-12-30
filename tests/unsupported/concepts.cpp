// A condition on a type, with its name.
//
// unsupported: 6 conceptos

template <typename T>
concept Small = sizeof(T) <= 4;

template <Small T>
T twice(T value) {
    return value * 2;
}

int main() { return twice(5); }
