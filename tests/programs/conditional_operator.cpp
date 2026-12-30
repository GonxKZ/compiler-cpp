// The operator ?: only computes one of its two values, and both have the same type.
//
// rows: N1-11, N1-12
// output:
//   (10) 10
//   (20) 20
//   (30) 30
//   4294967295
//   -1
//   1
//   4
//   1 50
//   50
//   one

extern "C" int printf(const char*, ...);

int say(int value) {
    printf("(%d) ", value);
    return value;
}

int main() {
    for (int i = -1; i <= 1; ++i) {
        printf("%d\n", i < 0 ? say(10) : i == 0 ? say(20) : say(30));
    }

    // The int becomes unsigned, because the other value is.
    int minus = -1;
    unsigned int one = 1;
    long long wide = true ? minus : one;
    printf("%lld\n", wide);
    // The int becomes a long long, and keeps its sign.
    printf("%lld\n", false ? 5000000000LL : minus);
    char letter = 'x';
    printf("%d\n", static_cast<int>(sizeof(true ? letter : letter)));
    printf("%d\n", static_cast<int>(sizeof(true ? letter : 0)));

    // It can also choose which variable changes.
    int a = 1;
    int b = 2;
    (a > b ? a : b) = 50;
    printf("%d %d\n", a, b);
    int* chosen = b > a ? &b : nullptr;
    printf("%d\n", *chosen);
    printf("%s\n", a == 1 ? "one" : "another");
    return 0;
}
