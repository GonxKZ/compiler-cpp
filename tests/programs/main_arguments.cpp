// main receives the words that are written after the name of the program.
//
// rows: N1-14
// arguments: one "two words" -3 "" last
// exit: 6
// output:
//   5
//   [one]
//   [two words]
//   [-3]
//   []
//   [last]
//   -6 1

extern "C" int printf(const char*, ...);
extern "C" int atoi(const char*);

int main(int argc, char** argv) {
    printf("%d\n", argc - 1);
    for (int i = 1; i < argc; ++i) {
        printf("[%s]\n", argv[i]);
    }
    printf("%d %d\n", atoi(argv[3]) * 2, argv[argc] == nullptr);
    return argc;
}
