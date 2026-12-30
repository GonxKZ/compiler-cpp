#define CUADRADO(x) ((x) * (x))
#define TEXTO(x) #x
#define UNIR(a, b) a##b
#define REGISTRAR(fmt, ...) registrar(fmt __VA_OPT__(,) __VA_ARGS__)
#define VERSION 3
#if defined(VERSION) && VERSION >= 2
int rama = 1;
#elif VERSION == 1
int rama = 2;
#else
#error version no soportada
#endif

#ifdef NO_DEFINIDA
esto no debe compilarse nunca;
#endif

int registrar(const char*, ...);
int UNIR(var, iable) = CUADRADO(3 + 1);
const char* t = TEXTO(a + b);

int main() {
    return variable + rama + __LINE__;
}
#undef VERSION
