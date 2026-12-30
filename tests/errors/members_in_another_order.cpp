// The names have to be in the order of the structure.
//
// error: 10:33

struct Point {
    int x, y;
};

int main() {
    Point point = {.y = 1, .x = 2};
    return point.x;
}
