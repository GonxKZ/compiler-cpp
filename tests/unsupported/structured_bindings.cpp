// A name for each member of a structure.
//
// unsupported: 11 enlaces estructurados

struct Point {
    int x, y;
};

int main() {
    Point point = {3, 4};
    auto [x, y] = point;
    return x * y;
}
