template <typename T>
concept Sumable = requires(T a, T b) {
    { a + b };
    a += b;
};

template <Sumable T>
T suma(T a, T b) {
    return a + b;
}

template <typename T>
    requires Sumable<T> && (sizeof(T) <= 8)
T doble(T a) {
    return a + a;
}

int main() { return suma(1, 2) + doble(3); }
