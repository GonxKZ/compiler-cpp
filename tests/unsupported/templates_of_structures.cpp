// A structure for any type and any size.
//
// unsupported: 5 plantillas

template <typename T, int SIZE>
struct Array {
    T values[SIZE];
};

int main() {
    Array<int, 3> array = {{1, 2, 3}};
    return array.values[2];
}
