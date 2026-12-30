// A structure that says which members can be used from outside.
//
// unsupported: 6 clases con métodos

struct Point {
public:
    int x, y;
};

int main() {
    Point point = {1, 2};
    return point.y;
}
