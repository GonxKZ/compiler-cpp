// Pointers that point to other pointers.
//
// rows: N1-02, N1-13
// output:
//   3 3 3
//   9
//   3 10
//   3
//   10 3
//   3 0
//   2 103 100

extern "C" int printf(const char*, ...);

void choose_larger(int* a, int* b, int** result) { *result = *a > *b ? a : b; }

void swap_pointers(int** a, int** b) {
    int* kept = *a;
    *a = *b;
    *b = kept;
}

int main() {
    int x = 3;
    int y = 9;
    int* p = &x;
    int* q = &y;
    int** pp = &p;
    int*** ppp = &pp;
    printf("%d %d %d\n", *p, **pp, ***ppp);

    *pp = q;
    printf("%d\n", *p);
    ***ppp = 10;
    printf("%d %d\n", x, y);
    **ppp = &x;
    printf("%d\n", *p);

    swap_pointers(&p, &q);
    printf("%d %d\n", *p, *q);
    int* larger = nullptr;
    choose_larger(p, q, &larger);
    *larger = 0;
    printf("%d %d\n", x, y);

    int* list[3] = {&x, &y, nullptr};
    int count = 0;
    for (int** each = list; *each; ++each) {
        **each += 100;
        ++count;
    }
    printf("%d %d %d\n", count, x, y);
    return 0;
}
