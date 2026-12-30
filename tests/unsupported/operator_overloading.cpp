// What a plus means between two structures.
//
// unsupported: 9 sobrecarga de operadores

struct Point {
    int x, y;
};

Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }

int main() {
    Point sum = Point{1, 2} + Point{3, 4};
    return sum.y;
}
