// Taking the address of a variable and going back to it.
//
// rows: N1-02, N1-13
// output:
//   5
//   8
//   11 -11
//   11 1
//   100 11
//   100
//   11
//   b

extern "C" int printf(const char*, ...);

void swap(int* a, int* b) {
    int kept = *a;
    *a = *b;
    *b = kept;
}

int main() {
    int value = 5;
    int* p = &value;
    printf("%d\n", *p);
    *p = 8;
    printf("%d\n", value);
    *p += 2;
    ++*p;
    printf("%d %d\n", value, -*p);
    printf("%d %d\n", *&value, &*p == &value);

    int other = 100;
    swap(&value, &other);
    printf("%d %d\n", value, other);
    // The two parameters can be the same variable.
    swap(p, &value);
    printf("%d\n", value);

    p = &other;
    long long wide = -1;
    long long* q = &wide;
    *q = *p;
    printf("%lld\n", wide);
    char letter = 'a';
    char* r = &letter;
    *r = *r + 1;
    printf("%c\n", letter);
    return 0;
}
