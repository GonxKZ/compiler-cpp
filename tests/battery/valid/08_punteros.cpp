int suma(const int* p, int n) {
    int total = 0;
    for (const int* q = p; q != p + n; ++q) {
        total += *q;
    }
    return total;
}

int main() {
    int v[4] = {1, 2, 3, 4};
    int* p = &v[1];
    *p = 10;
    char s[] = "abc";
    return suma(v, 4) + s[0];
}
