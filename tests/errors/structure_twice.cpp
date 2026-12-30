// The same structure is defined two times.
//
// error: 9:8

struct Point {
    int x;
};

struct Point {
    int y;
};

int main() { return 0; }
