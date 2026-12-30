// A variable of which each thread has its own.
//
// unsupported: 5 variables de hilo

thread_local int calls = 0;

int main() { return ++calls; }
