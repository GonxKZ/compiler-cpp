template <typename T> concept C = false;
template <C T> void f(T) {}
int main() { f(1); }
