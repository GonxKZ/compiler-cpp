int f(int) { return 1; }
int f(double) { return 2; }
int f(int a, int b = 3) = delete;
void intercambiar(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

int main() {
    int x = 1, y = 2;
    intercambiar(x, y);
    {
        int x = 5;
        y = x << 2 | 1;
    }
    return f(2.5) + x + y;
}
