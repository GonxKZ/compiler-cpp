// # turns an argument into a text, as it is written.
//
// rows: N2-01
// output:
//   [a + b]
//   [a + b]
//   ["quoted\n"]
//   ['\0' "\\"]
//   []
//   [LIMIT] [100]
//   value * 2 = 10
//   LIMIT = 100

// clang-format off

extern "C" int printf(const char*, ...);

#define TEXT(x) #x
#define TEXT_OF_VALUE(x) TEXT(x)
#define SHOW(expression) printf("%s = %d\n", #expression, expression)
#define LIMIT 100

int main() {
    printf("[%s]\n", TEXT(a + b));
    printf("[%s]\n", TEXT(  a   +   b  ));
    printf("[%s]\n", TEXT("quoted\n"));
    printf("[%s]\n", TEXT('\0' "\\"));
    printf("[%s]\n", TEXT());
    printf("[%s] [%s]\n", TEXT(LIMIT), TEXT_OF_VALUE(LIMIT));
    int value = 5;
    SHOW(value * 2);
    SHOW(LIMIT);
    return 0;
}
