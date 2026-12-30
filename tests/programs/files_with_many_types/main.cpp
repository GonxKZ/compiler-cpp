// Calls between files with every kind of parameter: the names and the registers have to agree.
//
// rows: N2-02, N1-15, N1-02, N1-01
// output:
//   66
//   562
//   6
//   16
//   4

extern "C" int printf(const char*, ...);

long long mix(char a, unsigned char b, short c, unsigned short d, int e, unsigned int f, long g,
              unsigned long h, long long i, unsigned long long j, bool k);
int through_pointers(const int* a, int** b, const char* c, void* d, const void* e);
extern "C" int with_name_of_c(int value);
void nothing();
extern int table[2][2];

int main() {
    printf("%lld\n", mix(-1, 2, -3, 4, -5, 6, -7, 8, -9, 10, true));
    int value = 5;
    int* pointer = &value;
    printf("%d\n", through_pointers(&value, &pointer, "text", &value, nullptr));
    printf("%d\n", value);
    printf("%d\n", with_name_of_c(4));
    nothing();
    printf("%d\n", table[1][0]);
    return 0;
}
