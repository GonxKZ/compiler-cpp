extern int table[2][2];
int table[2][2] = {{1, 2}, {3, 4}};

long long mix(char a, unsigned char b, short c, unsigned short d, int e, unsigned int f, long g,
              unsigned long h, long long i, unsigned long long j, bool k) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6LL * f + 7 * g + 8LL * h + 9 * i +
           static_cast<long long>(10 * j) + 11 * k;
}

int through_pointers(const int* a, int** b, const char* c, void* d, const void* e) {
    int before = *a;
    **b = 6;
    return before * 100 + *static_cast<int*>(d) * 10 + (c[1] == 'e') + (e == nullptr);
}

extern "C" int with_name_of_c(int value) { return value * value; }

void nothing() { ++table[1][0]; }
