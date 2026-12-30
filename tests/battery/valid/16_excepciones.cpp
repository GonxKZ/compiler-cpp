struct Error {
    int codigo;
};

int dividir(int a, int b) {
    if (b == 0) throw Error{42};
    return a / b;
}

int main() {
    try {
        return dividir(1, 0);
    } catch (const Error& e) {
        return e.codigo;
    } catch (...) {
        return -1;
    }
}
