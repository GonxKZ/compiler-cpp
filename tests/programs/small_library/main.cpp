// A small library as people write it: a header with what it offers and constants for its users.
//
// rows: N1-20, N1-21, N1-22, N1-14
// options: -I include -D STACK_SIZE=4
// output:
//   4 of 6
//    16 9 4 1 -1

#include <stack.h>

extern "C" int printf(const char*, ...);

int values[STACK_SIZE];
int used = 0;

bool push(int value) {
    if (used == STACK_SIZE) {
        return false;
    }
    values[used++] = value;
    return true;
}

int pop() { return used == 0 ? EMPTY : values[--used]; }

int main() {
    int accepted = 0;
    for (int i = 1; i <= 6; ++i) {
        accepted += push(i * i);
    }
    printf("%d of 6\n", accepted);
    for (int i = 0; i < 5; ++i) {
        printf(" %d", pop());
    }
    printf("\n");
    return 0;
}
