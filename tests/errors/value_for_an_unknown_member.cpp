// There is a value for a member that the structure does not have.
//
// error: 10:29

struct Point {
    int x, y;
};

int main() {
    Point point = {.x = 1, .z = 2};
    return point.x;
}
