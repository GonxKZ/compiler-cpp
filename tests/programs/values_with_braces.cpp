// The braces also give the first value of a variable that is not an array, or zero if they are
// empty.
//
// rows: N2-17, N2-15
// output:
//   5 6 0 255 1
//   3 4 0 0 8 9
//   3 5 0 abc
//   3 6 x
//   1 3
//   2 0
//   9 0

extern "C" int printf(const char*, ...);

struct Point {
    int x;
    int y;
    int z;
};

struct Line {
    Point from;
    Point to;
    char name[4];
};

int main() {
    int a{5};
    int b = {6};
    int zero{};
    unsigned char byte{255};
    int* none{};
    printf("%d %d %d %d %d\n", a, b, zero, byte, none == nullptr);

    Point full = {1, 2, 3};
    Point some = {4};
    Point empty{};
    Point direct{7, 8, 9};
    printf("%d %d %d %d %d %d\n", full.z, some.x, some.z, empty.x, direct.y, direct.z);

    Line line = {{1, 2, 3}, {4, 5}, "abc"};
    printf("%d %d %d %s\n", line.from.z, line.to.y, line.to.z, line.name);
    // The inner braces can be missing.
    Line flat = {1, 2, 3, 4, 5, 6, {'x'}};
    printf("%d %d %s\n", flat.from.z, flat.to.z, flat.name);

    Point points[2] = {{1, 1, 1}, full};
    printf("%d %d\n", points[0].z, points[1].z);
    int list[3]{1, 2};
    printf("%d %d\n", list[1], list[2]);
    full = {9, 9};
    printf("%d %d\n", full.x, full.z);
    return 0;
}
