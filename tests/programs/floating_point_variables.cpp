// Numbers with decimals in global variables, in arrays and through pointers.
//
// rows: N2-14, N1-18, N1-03
// output:
//   2.500 -0.125 3.000
//   2.5 0.0
//   80
//   5.00 10.50
//   -0.125 0.125

extern "C" int printf(const char*, ...);

double global = 2.5;
float global_float = -0.125f;
double from_an_int = 3;
const double TABLE[3] = {0.5, 1.5, 2.5};
float zeros[4];
double minus_zero = -0.0;

int main() {
    printf("%.3f %.3f %.3f\n", global, global_float, from_an_int);
    printf("%.1f %.1f\n", TABLE[2], zeros[3]);
    // The bytes of a variable can be read as characters. The sign is in the last one.
    printf("%x\n", reinterpret_cast<unsigned char*>(&minus_zero)[7]);

    double* p = &global;
    *p *= 2;
    float matrix[2][2] = {{1, 2}, {3, 4.5f}};
    double total = 0;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            total += matrix[i][j];
        }
    }
    printf("%.2f %.2f\n", global, total);

    zeros[1] = global_float;
    zeros[2] = -zeros[1];
    printf("%.3f %.3f\n", zeros[1], zeros[2]);
    return 0;
}
