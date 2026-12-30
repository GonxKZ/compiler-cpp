// Dividing numbers with a sign truncates toward zero, and the remainder has the sign of the
// dividend.
//
// rows: N1-06
// output:
//   7 / 2 = 3, 7 % 2 = 1
//   -7 / 2 = -3, -7 % 2 = -1
//   7 / -2 = -3, 7 % -2 = 1
//   -7 / -2 = 3, -7 % -2 = -1
//   1 / 3 = 0, 1 % 3 = 1
//   -1 / 3 = 0, -1 % 3 = -1
//   0 / -5 = 0, 0 % -5 = 0
//   -2147483648 / 2 = -1073741824, -2147483648 % 2 = 0
//   -2147483648 / 2147483647 = -1, -2147483648 % 2147483647 = -1
//   2147483647 / -2147483648 = 0, 2147483647 % -2147483648 = 2147483647
//   7 / -2 = -3, remainder 1
//   -10000000000 / 3 = -3333333333, remainder -1
//   -9223372036854775808 / 10 = -922337203685477580, remainder -8
//   5 / -9223372036854775807 = 0, remainder 5

extern "C" int printf(const char*, ...);

void divide(int a, int b) { printf("%d / %d = %d, %d %% %d = %d\n", a, b, a / b, a, b, a % b); }

void divide_wide(long long a, long long b) {
    printf("%lld / %lld = %lld, remainder %lld\n", a, b, a / b, a % b);
}

int main() {
    divide(7, 2);
    divide(-7, 2);
    divide(7, -2);
    divide(-7, -2);
    divide(1, 3);
    divide(-1, 3);
    divide(0, -5);
    divide(-2147483647 - 1, 2);
    divide(-2147483647 - 1, 2147483647);
    divide(2147483647, -2147483647 - 1);

    divide_wide(7, -2);
    divide_wide(-10000000000, 3);
    divide_wide(-9223372036854775807 - 1, 10);
    divide_wide(5, -9223372036854775807);
    return 0;
}
