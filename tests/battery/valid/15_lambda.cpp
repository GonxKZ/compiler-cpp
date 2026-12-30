int main() {
    int base = 10;
    auto sumar = [&base](auto x) mutable -> int { return base += x; };
    int v[] = {1, 2, 3};
    for (auto e : v) {
        sumar(e);
    }
    if (auto r = sumar(0); r > 5) return r;
    return 0;
}
