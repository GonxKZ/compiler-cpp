// A variable that has to be at a multiple of 64.
//
// unsupported: 5 alineación a medida

alignas(64) char buffer[128];

int main() { return buffer[0]; }
