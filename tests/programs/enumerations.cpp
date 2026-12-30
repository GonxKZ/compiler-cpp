// The names of an enumeration are numbers, each one after the previous one unless it says another.
//
// rows: N2-06
// output:
//   0 1 10 11 1 21
//   green another 2
//   red
//   3
//   251 1 4
//   1 1
//   7 11

extern "C" int printf(const char*, ...);

enum Color { RED, GREEN, BLUE = 10, YELLOW, SAME_AS_GREEN = GREEN, LAST = BLUE + YELLOW };

enum { SIZE = 3 };

enum Small : unsigned char { FIRST = 250, SECOND };

enum Signed { MINUS = -1, ZERO, ONE };

const char* name(Color color) {
    return color == RED ? "red" : color == GREEN ? "green" : "another";
}

int main() {
    printf("%d %d %d %d %d %d\n", RED, GREEN, BLUE, YELLOW, SAME_AS_GREEN, LAST);
    Color color = GREEN;
    printf("%s %s %d\n", name(color), name(BLUE), color + 1);
    color = static_cast<Color>(0);
    printf("%s\n", name(color));

    int values[SIZE] = {1, 2, 3};
    printf("%d\n", values[SIZE - 1]);
    printf("%d %d %d\n", SECOND, static_cast<int>(sizeof(Small)), static_cast<int>(sizeof(Color)));
    printf("%d %d\n", MINUS < ZERO, ONE);

    enum Local { INSIDE = 7 } local = INSIDE;
    printf("%d %d\n", local, Color::YELLOW);
    return 0;
}
