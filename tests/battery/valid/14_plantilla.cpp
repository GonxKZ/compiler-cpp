template <typename T, int N>
class Vector {
public:
    T& operator[](int i) { return datos_[i]; }
    static constexpr int tam() { return N; }

private:
    T datos_[N]{};
};

template <typename T>
T maximo(T a, T b) {
    return a > b ? a : b;
}

int main() {
    Vector<Vector<int, 2>, 3> m;
    m[1][1] = 4;
    return maximo<int>(m[1][1], Vector<int, 5>::tam());
}
