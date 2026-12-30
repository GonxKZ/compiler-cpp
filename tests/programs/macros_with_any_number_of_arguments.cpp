// __VA_ARGS__ is the rest of the arguments, and __VA_OPT__ only exists if there are some.
//
// rows: N2-01, N1-16
// output:
//   nothing more
//   1 2
//   log: alone
//   log: 3 and text
//   [a, b ,c] []
//   1 3
//   1 2 5
//   3 6

// clang-format off

extern "C" int printf(const char*, ...);

#define PRINT(...) printf(__VA_ARGS__)
#define LOG(format, ...) printf("log: " format "\n" __VA_OPT__(, ) __VA_ARGS__)
#define TEXT(...) #__VA_ARGS__
#define SUM(first, ...) (first __VA_OPT__(+) __VA_ARGS__)
#define COUNT(...) COUNT_ARGUMENTS(__VA_ARGS__, 5, 4, 3, 2, 1)
#define COUNT_ARGUMENTS(a, b, c, d, e, count, ...) count
#define LIST(name, ...) int name[] = {__VA_ARGS__}

int main() {
    PRINT("nothing more\n");
    PRINT("%d %d\n", 1, 2);
    LOG("alone");
    LOG("%d and %s", 3, "text");
    printf("[%s] [%s]\n", TEXT(a, b ,c), TEXT());
    printf("%d %d\n", SUM(1), SUM(1, 2));
    printf("%d %d %d\n", COUNT(x), COUNT(x, y), COUNT(a, b, c, d, e));
    LIST(values, 4, 5, 6);
    printf("%d %d\n", static_cast<int>(sizeof(values) / sizeof(int)), values[2]);
    return 0;
}
