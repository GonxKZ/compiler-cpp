// Structures with other structures and with arrays inside, and arrays of structures.
//
// rows: N2-15, N1-03
// output:
//   12 # 2
//   12 15 18
//   2 4
//   . # 72

extern "C" int printf(const char*, ...);

struct Point {
    int x, y;
};

struct Rectangle {
    Point corners[2];
    struct Style {
        char letter;
        int width;
    } style;
};

int area(const Rectangle* rectangle) {
    const Point* corners = rectangle->corners;
    return (corners[1].x - corners[0].x) * (corners[1].y - corners[0].y);
}

Rectangle global[3];

int main() {
    Rectangle rectangle;
    rectangle.corners[0].x = 1;
    rectangle.corners[0].y = 1;
    rectangle.corners[1].x = 5;
    rectangle.corners[1].y = 4;
    rectangle.style.letter = '#';
    rectangle.style.width = 2;
    printf("%d %c %d\n", area(&rectangle), rectangle.style.letter, rectangle.style.width);

    for (int i = 0; i < 3; ++i) {
        global[i] = rectangle;
        global[i].corners[1].x += i;
        (global + i)->style.width *= i;
    }
    printf("%d %d %d\n", area(&global[0]), area(&global[1]), area(&global[2]));
    printf("%d %d\n", rectangle.style.width, global[2].style.width);

    Rectangle::Style style = global[1].style;
    style.letter = '.';
    printf("%c %c %d\n", style.letter, global[1].style.letter, static_cast<int>(sizeof(global)));
    return 0;
}
