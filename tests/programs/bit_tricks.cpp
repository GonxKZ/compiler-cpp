// Usual tricks with bits: counting them, turning them around and moving them in a circle.
//
// rows: N1-07, N1-14, N1-19
// output:
//   13 0 32
//   1e6a2c48 80000000
//   23456781 91a2b3c
//   78563412
//   0 1 0

extern "C" int printf(const char*, ...);

int count_ones(unsigned int value) {
    int count = 0;
    while (value != 0) {
        value &= value - 1;
        ++count;
    }
    return count;
}

unsigned int reverse(unsigned int value) {
    unsigned int result = 0;
    for (int i = 0; i < 32; ++i) {
        result = result << 1 | (value & 1);
        value >>= 1;
    }
    return result;
}

unsigned int rotate_left(unsigned int value, int distance) {
    return value << distance | value >> (32 - distance);
}

unsigned int swap_bytes(unsigned int value) {
    return value >> 24 | (value >> 8 & 0xFF00) | (value & 0xFF00) << 8 | value << 24;
}

bool is_power_of_two(unsigned int value) { return value != 0 && (value & (value - 1)) == 0; }

int main() {
    unsigned int value = 0x12345678;
    printf("%d %d %d\n", count_ones(value), count_ones(0), count_ones(0xFFFFFFFF));
    printf("%x %x\n", reverse(value), reverse(1));
    printf("%x %x\n", rotate_left(value, 4), rotate_left(value, 31));
    printf("%x\n", swap_bytes(value));
    printf("%d %d %d\n", is_power_of_two(0), is_power_of_two(4096), is_power_of_two(4097));
    return 0;
}
