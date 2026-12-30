// A static variable that takes its value the first time that the function is called.
//
// unsupported: 6 inicialización dinámica

int remember(int value) {
    static int first = value;
    return first;
}

int main() {
    remember(5);
    return remember(6);
}
