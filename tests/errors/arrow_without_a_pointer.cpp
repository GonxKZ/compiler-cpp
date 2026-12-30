// -> is for pointers, and this is the structure itself.
//
// error: 11:17

struct Point {
    int x, y;
};

int main() {
    Point point = {1, 2};
    return point->x;
}
