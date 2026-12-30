// A function can be used before it is written if it has been declared, even more than once.
//
// rows: N1-14
// output:
//   1 0 1
//   12
//   line

extern "C" int printf(const char*, ...);

bool is_odd(int n);
bool is_even(int);
int area(int width, int height);
int area(int, int);
void print_line();

int main() {
    printf("%d %d %d\n", is_even(10), is_odd(10), is_odd(7));
    printf("%d\n", area(3, 4));
    print_line();
    return 0;
}

bool is_even(int n) { return n == 0 || is_odd(n - 1); }

bool is_odd(int n) { return n != 0 && is_even(n - 1); }

int area(int a, int b) { return a * b; }

void print_line() { printf("line\n"); }
