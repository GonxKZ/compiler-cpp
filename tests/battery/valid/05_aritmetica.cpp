int main() {
    int a = 7;
    int b = 3;
    int c = a * b + a / b - a % b;
    unsigned int d = 0xFFu;
    double e = 1.5e-3;
    return c + static_cast<int>(d) + static_cast<int>(e);
}
