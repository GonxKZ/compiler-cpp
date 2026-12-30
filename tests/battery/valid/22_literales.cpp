#include <cstddef>
unsigned long long operator""_km(unsigned long long v) { return v * 1000; }

const char* crudo = R"sep(linea "1"
linea \n 2 // no es comentario
)sep";
const char* con_barra = "http://ejemplo /* tampoco */ fin";
const char32_t* u32 = U"\U0001F600";
const char8_t* u8c = u8"ñ";
const wchar_t ancho = L'\x41';
char escapes[] = {'\n', '\0', '\'', '\\', '\x7f', '\101', '\a'};
long grande = 1'000'000L;
int binario = 0b1010'0101;
int octal = 0755;
double hexa = 0x1.8p3;
float f1 = .5f, f2 = 1e+10f, f3 = 2.;
int \u00e1rbol = 3;

int main() { return static_cast<int>(5_km) + \u00e1rbol; }
