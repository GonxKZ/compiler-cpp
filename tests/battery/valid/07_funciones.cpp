int fib(int n);

int doble(int n) { return 2 * n; }

int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() { return doble(fib(10)); }
