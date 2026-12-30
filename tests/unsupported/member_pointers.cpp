// A variable that says which member to look at.
//
// unsupported: 10 punteros a miembro

struct Point {
    int x, y;
};

int main() {
    int Point::* member = &Point::y;
    Point point = {3, 4};
    return point.*member;
}
