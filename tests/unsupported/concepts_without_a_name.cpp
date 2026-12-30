// A condition written where it is needed.
//
// unsupported: 6 conceptos

template <typename T>
    requires(sizeof(T) == 4)
T twice(T value) {
    return value * 2;
}

int main() { return twice(5); }
