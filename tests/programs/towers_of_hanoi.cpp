// Each call moves a tower with two calls more and one move between them.
//
// rows: N1-14, N1-15
// output:
//    1AC 2AB 1CB 3AC 1BA 2BC 1AC
//   7
//   4102

extern "C" int printf(const char*, ...);

int moves = 0;

void move(int disks, char from, char to, char other, bool print) {
    if (disks == 0) {
        return;
    }
    move(disks - 1, from, other, to, print);
    ++moves;
    if (print) {
        printf(" %d%c%c", disks, from, to);
    }
    move(disks - 1, other, to, from, print);
}

int main() {
    move(3, 'A', 'C', 'B', true);
    printf("\n%d\n", moves);
    move(12, 'A', 'C', 'B', false);
    printf("%d\n", moves);
    return 0;
}
