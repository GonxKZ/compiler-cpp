// Storing a number in a smaller type keeps the bits that fit.
//
// rows: N1-12
// output:
//   0: 0 0 0 0 0 0
//   -1: -1 4294967295 -1 65535 -1 255
//   127: 127 127 127 127 127 127
//   128: 128 128 128 128 -128 128
//   255: 255 255 255 255 -1 255
//   256: 256 256 256 256 0 0
//   32768: 32768 32768 -32768 32768 0 0
//   65535: 65535 65535 -1 65535 -1 255
//   2147483648: -2147483648 2147483648 0 0 0 0
//   4294967295: -1 4294967295 -1 65535 -1 255
//   -2147483649: 2147483647 2147483647 -1 65535 -1 255
//   1311768467463790320: -1698898192 2596069104 -8464 57072 -16 240

extern "C" int printf(const char*, ...);

void convert(long long value) {
    int as_int = static_cast<int>(value);
    unsigned int as_unsigned = static_cast<unsigned int>(value);
    short as_short = static_cast<short>(value);
    unsigned short as_unsigned_short = static_cast<unsigned short>(value);
    signed char as_char = static_cast<signed char>(value);
    unsigned char as_unsigned_char = static_cast<unsigned char>(value);
    printf("%lld: %d %u %d %d %d %d\n", value, as_int, as_unsigned, as_short, as_unsigned_short,
           as_char, as_unsigned_char);
}

int main() {
    convert(0);
    convert(-1);
    convert(127);
    convert(128);
    convert(255);
    convert(256);
    convert(32768);
    convert(65535);
    convert(2147483648);
    convert(4294967295);
    convert(-2147483649);
    convert(1311768467463790320);
    return 0;
}
