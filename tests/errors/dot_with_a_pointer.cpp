// A pointer has no members. What it points to does.
//
// error: 12:19

struct Point {
    int x, y;
};

int main() {
    Point point = {1, 2};
    Point* pointer = &point;
    return pointer.x;
}
