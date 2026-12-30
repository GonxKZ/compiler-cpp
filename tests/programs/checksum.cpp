// The CRC-32 of a text, whose table is computed when the program starts.
//
// rows: N1-07, N1-18, N1-03
// output:
//   00000000
//   cbf43926
//   414fa339

extern "C" int printf(const char*, ...);

unsigned int table[256];

void fill_table() {
    for (unsigned int i = 0; i < 256; ++i) {
        unsigned int value = i;
        for (int bit = 0; bit < 8; ++bit) {
            value = value & 1 ? value >> 1 ^ 0xEDB88320u : value >> 1;
        }
        table[i] = value;
    }
}

unsigned int checksum(const char* text) {
    unsigned int value = 0xFFFFFFFF;
    for (; *text; ++text) {
        value = table[(value ^ static_cast<unsigned char>(*text)) & 0xFF] ^ value >> 8;
    }
    return ~value;
}

int main() {
    fill_table();
    printf("%08x\n", checksum(""));
    printf("%08x\n", checksum("123456789"));
    printf("%08x\n", checksum("The quick brown fox jumps over the lazy dog"));
    return 0;
}
