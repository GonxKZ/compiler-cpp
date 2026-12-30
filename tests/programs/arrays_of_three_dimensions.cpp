// The address of an element of three dimensions needs the size of the two last ones.
//
// rows: N1-03
// output:
//   1476
//   123 110 100
//   23
//   96 48 16
//   6 3

extern "C" int printf(const char*, ...);

int sum(const int cube[][3][4], int layers) {
    int total = 0;
    for (int i = 0; i < layers; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 4; ++k) {
                total += cube[i][j][k];
            }
        }
    }
    return total;
}

int main() {
    int cube[2][3][4];
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 4; ++k) {
                cube[i][j][k] = i * 100 + j * 10 + k;
            }
        }
    }
    const int* all = &cube[0][0][0];
    printf("%d\n", sum(cube, 2));
    printf("%d %d %d\n", cube[1][2][3], *cube[1][1], **cube[1]);
    printf("%d\n", static_cast<int>(&cube[1][2][3] - all));
    printf("%d %d %d\n", static_cast<int>(sizeof(cube)), static_cast<int>(sizeof(cube[0])),
           static_cast<int>(sizeof(cube[0][0])));

    short small[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};
    int i = 1;
    printf("%d %d\n", small[i][0][i], small[i - 1][i][0]);
    return 0;
}
