// The structure has no member with that name.
//
// error: 11:18

struct Point {
    int x, y;
};

int main() {
    Point point = {1, 2};
    return point.z;
}
