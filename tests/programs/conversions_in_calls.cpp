// The arguments become the type of the parameters, and what is returned, the type of the function.
//
// rows: N1-12, N1-14
// output:
//   44 255
//   -56 56
//   -10
//   255 253
//   -32768
//   0 1
//   4294967291

extern "C" int printf(const char*, ...);

int take_byte(unsigned char value) { return value; }

int take_signed_byte(signed char value) { return value; }

long long take_wide(long long value) { return value * 2; }

unsigned char return_byte(int value) { return value; }

short return_short(int value) { return value + 1; }

bool return_bool(int value) { return value & 6; }

unsigned int return_unsigned(int value) { return value; }

int main() {
    printf("%d %d\n", take_byte(300), take_byte(-1));
    printf("%d %d\n", take_signed_byte(200), take_signed_byte(-200));
    int minus = -5;
    printf("%lld\n", take_wide(minus));
    printf("%d %d\n", return_byte(511), return_byte(-3));
    printf("%d\n", return_short(32767));
    printf("%d %d\n", return_bool(9), return_bool(2));
    long long wide = return_unsigned(minus);
    printf("%lld\n", wide);
    return 0;
}
