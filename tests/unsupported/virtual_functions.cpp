// A function that each kind of object does in its own way.
//
// unsupported: 6 herencia

struct Shape {
    virtual int sides() const { return 0; }
};

struct Square : Shape {
    int sides() const override { return 4; }
};

int count(const Shape& shape) { return shape.sides(); }

int main() {
    Square square;
    return count(square);
}
