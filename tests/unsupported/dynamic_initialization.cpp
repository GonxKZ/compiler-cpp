// A global variable whose value only a call can give.
//
// unsupported: 7 inicialización dinámica

int read_configuration() { return 5; }

int configuration = read_configuration();

int main() { return configuration; }
