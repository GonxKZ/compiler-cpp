// The two forms of ++ and --: before the variable, they give the new value, and after it, the old.
//
// rows: N1-10
// output:
//   6 6 7
//   6 6 5
//   7
//   255 0
//   255
//   18446744073709551615
//   32767
//   10 20 21 21

extern "C" int printf(const char*, ...);

int main() {
    int a = 5;
    int before = ++a;
    int after = a++;
    printf("%d %d %d\n", before, after, a);
    before = --a;
    after = a--;
    printf("%d %d %d\n", before, after, a);
    // The one before the variable gives the variable itself.
    ++ ++a;
    printf("%d\n", a);

    unsigned char top = 255;
    int old = top++;
    printf("%d %d\n", old, top);
    --top;
    printf("%d\n", top);
    unsigned long long wide = 0;
    --wide;
    printf("%llu\n", wide);
    short low = -32768;
    low--;
    printf("%d\n", low);

    int values[3] = {10, 20, 30};
    int* p = values;
    int first = *p++;
    int second = *p;
    int changed = ++*p;
    printf("%d %d %d %d\n", first, second, changed, values[1]);
    return 0;
}
