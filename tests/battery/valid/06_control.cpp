int main() {
    int suma = 0;
    for (int i = 0; i < 10; ++i) {
        if (i % 2 == 0) {
            suma += i;
        } else {
            suma -= 1;
        }
    }
    while (suma > 3) {
        --suma;
    }
    do {
        ++suma;
    } while (suma < 5);
    return suma;
}
