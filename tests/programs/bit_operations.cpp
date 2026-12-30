// The four operations of bits, with types of every size.
//
// rows: N1-07
// output:
//   8 -2 -10 -13 5
//   f000f0 fff0fff0 ff00ff00 f0f0f0f
//   123400009abc0000 ffff5678ffffdef0 edcb56786543def0 edcba9876543210f
//   123456789abcdef0
//   -241 15
//   0 0

extern "C" int printf(const char*, ...);

int main() {
    int a = 12;
    int b = -6;
    printf("%d %d %d %d %d\n", a & b, a | b, a ^ b, ~a, ~b);

    unsigned int c = 0xF0F0F0F0u;
    unsigned int d = 0x0FF00FF0u;
    printf("%x %x %x %x\n", c & d, c | d, c ^ d, ~c);

    unsigned long long e = 0xFFFF0000FFFF0000ULL;
    unsigned long long f = 0x123456789ABCDEF0ULL;
    printf("%llx %llx %llx %llx\n", e & f, e | f, e ^ f, ~f);

    // The int extends its sign up to 64 bits.
    printf("%llx\n", f & b);

    unsigned char g = 0xF0;
    unsigned char h = ~g;
    printf("%d %d\n", ~g, h);
    printf("%d %d\n", true & false, true ^ true);
    return 0;
}
