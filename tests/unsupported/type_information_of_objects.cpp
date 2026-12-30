// Going from the base to what the object really is.
//
// unsupported: 16 información de tipos

struct Shape {
    virtual ~Shape() {}
};

struct Circle : Shape {
    int radius = 5;
};

int main() {
    Circle circle;
    Shape* shape = &circle;
    Circle* found = dynamic_cast<Circle*>(shape);
    return found ? found->radius : 0;
}
