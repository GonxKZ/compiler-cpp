class Contador {
public:
    explicit Contador(int inicial) : valor_(inicial) {}
    void sumar(int n) { valor_ += n; }
    int valor() const { return valor_; }

private:
    int valor_;
};

int main() {
    Contador c(3);
    c.sumar(4);
    return c.valor();
}
