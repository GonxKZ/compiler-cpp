// Structures among other arguments, before and after the fourth, and with numbers with decimals.
//
// rows: N2-16, N2-14, N1-15, N2-15, N2-17
// output:
//   1 3 4 70 5 3 4 10 103
//   78
//   10
//   2.50 5.00
//   2.50 1.25
//   4 4 -1

extern "C" int printf(const char*, ...);

struct Small {
    short a, b;
};

struct Decimals {
    double x, y;
};

struct OneDecimal {
    float value;
};

struct Big {
    int values[7];
};

int mix(int a, Small b, Big c, long long d, Small e, Big f, char g) {
    printf("%d %d %d %d %lld %d %d %d %d\n", a, b.a, b.b, c.values[6], d, e.a, e.b, f.values[0], g);
    f.values[0] = 0;
    return a + b.b + c.values[6] + e.a + f.values[0];
}

Decimals middle(Decimals a, Decimals b) {
    Decimals result = {(a.x + b.x) / 2, (a.y + b.y) / 2};
    return result;
}

OneDecimal twice(OneDecimal number) {
    number.value *= 2;
    return number;
}

Big fill(int first, Small step, int second, int third, int fourth) {
    Big result = {{first, second, third, fourth, step.a, step.b, -1}};
    return result;
}

int main() {
    Small small = {3, 4};
    Big big = {{10, 20, 30, 40, 50, 60, 70}};
    printf("%d\n", mix(1, small, big, 5, small, big, 'g'));
    printf("%d\n", big.values[0]);

    Decimals a = {1, 2};
    Decimals b = {4, 8};
    Decimals between = middle(a, b);
    printf("%.2f %.2f\n", between.x, between.y);
    OneDecimal number = {1.25f};
    printf("%.2f %.2f\n", twice(number).value, number.value);
    Big filled = fill(1, small, 2, 3, 4);
    printf("%d %d %d\n", filled.values[3], filled.values[5], filled.values[6]);
    return 0;
}
