// What constexpr, constinit and static_assert ask of the compiler: to know the value.
//
// rows: N2-08, N1-03
// output:
//   36 32 early
//   1099511627776 1 c
//   32

extern "C" int printf(const char*, ...);

constexpr int WIDTH = 8;
constexpr int AREA = WIDTH * WIDTH / 2;
constexpr unsigned long long LARGE = 1ULL << 40;
constexpr bool IS_WIDE = AREA > 30 && WIDTH != 0;
constexpr char LETTER = 'a' + 2;
constinit int counter = AREA + 1;
constinit const char* title = "early";

static_assert(sizeof(long) == 4, "long has 32 bits in Windows");
static_assert(AREA == 32);
static_assert(IS_WIDE && LETTER == 'c');
static_assert(-7 / 2 == -3 && -7 % 2 == -1 && (-7 >> 1) == -4);
static_assert(static_cast<unsigned char>(300) == 44);

int values[AREA];

int main() {
    constexpr int LOCAL = AREA % 5;
    static_assert(LOCAL == 2);
    int more[LOCAL + 1] = {1, 2, 3};
    counter += more[LOCAL];
    printf("%d %d %s\n", counter, static_cast<int>(sizeof(values) / sizeof(int)), title);
    printf("%llu %d %c\n", LARGE, IS_WIDE, LETTER);
    const int* address = &AREA;
    printf("%d\n", *address);
    return 0;
}
