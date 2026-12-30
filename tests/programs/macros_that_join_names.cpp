// ## makes one word from two.
//
// rows: N2-01
// output:
//   10 20
//   80 25
//   1234
//   1 2
//   2 32
//   7 8

extern "C" int printf(const char*, ...);

#define JOIN(a, b) a##b
#define JOIN_VALUES(a, b) JOIN(a, b)
#define VARIABLE(n) value_##n
#define DEFINE_GETTER(name, result) \
    int get_##name() { return result; }
#define PREFIX first

DEFINE_GETTER(width, 80)
DEFINE_GETTER(height, 25)

int main() {
    int VARIABLE(1) = 10;
    int VARIABLE(2) = 20;
    printf("%d %d\n", value_1, value_2);
    printf("%d %d\n", get_width(), get_height());
    printf("%d\n", JOIN(12, 34));

    int PREFIX_value = 1;
    int first_value = 2;
    // The arguments of ## are not replaced, unless another macro does it before.
    printf("%d %d\n", JOIN(PREFIX, _value), JOIN_VALUES(PREFIX, _value));
    int total = 5;
    total JOIN(-, =) 3;
    printf("%d %d\n", total, total JOIN(<, <) 4);
    printf("%d %d\n", JOIN(, 7), JOIN(8, ));
    return 0;
}
