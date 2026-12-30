// A structure with a function inside.
//
// unsupported: 8 clases con métodos

struct Rectangle {
    int width, height;

    int area() const { return width * height; }
};

int main() {
    Rectangle rectangle = {3, 4};
    return rectangle.area();
}
