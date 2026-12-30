// A small picture of the Mandelbrot set, drawn with letters.
//
// rows: N2-14, N1-19
// output:
//   ................................
//   ..................----#.........
//   ...............----+##+---......
//   .........------++#########--....
//   ......---+##+++############-....
//   .########################+--....
//   ......---+##+++############-....
//   .........------++#########--....
//   ...............----+##+---......
//   ..................----#.........
//   ................................

extern "C" int printf(const char*, ...);

int steps(double x, double y) {
    double a = 0;
    double b = 0;
    int count = 0;
    while (a * a + b * b <= 4 && count < 50) {
        double next = a * a - b * b + x;
        b = 2 * a * b + y;
        a = next;
        ++count;
    }
    return count;
}

int main() {
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 32; ++column) {
            int count = steps(-2.0625 + column * 0.09375, -1.25 + row * 0.25);
            printf("%c", count == 50 ? '#' : count > 10 ? '+' : count > 4 ? '-' : '.');
        }
        printf("\n");
    }
    return 0;
}
