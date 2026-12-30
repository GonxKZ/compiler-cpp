struct Figura {
    virtual ~Figura() = default;
    virtual double area() const = 0;
};

struct Cuadrado final : public Figura {
    double lado = 2.0;
    double area() const override { return lado * lado; }
};

int main() {
    Cuadrado c;
    const Figura& f = c;
    return static_cast<int>(f.area());
}
