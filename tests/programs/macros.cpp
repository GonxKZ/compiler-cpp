// A macro without parameters is replaced by its text, which is then read again.
//
// rows: N1-21
// output:
//   10 12 22
//   hello 5
//   10 2 3
//   TEN 20

// clang-format off

#define TEN 10
#define SUM TEN + 1
#define SUM_WITH_PARENTHESES (TEN + 1)
#define NOTHING
#define GREETING "hello"
#define FOREVER while (true)
#define FIRST SECOND
#define SECOND 2
#define LONG_ONE \
    1 +          \
        2

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d %d\n", TEN, SUM * 2, SUM_WITH_PARENTHESES * 2);
    printf("%s %d\n", GREETING, NOTHING 5);
    int i = 0;
    FOREVER {
        if (++i == TEN) {
            break;
        }
    }
    // SECOND did not exist when FIRST was defined, and it does not matter.
    printf("%d %d %d\n", i, FIRST, LONG_ONE);
    // In a text or as a part of another name, nothing is replaced.
    int TEN_MORE = 20;
    printf("TEN %d\n", TEN_MORE);
    return 0;
}
