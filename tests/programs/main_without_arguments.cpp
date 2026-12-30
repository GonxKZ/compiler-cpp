// Without words after the name of the program, main only receives that name.
//
// rows: N1-14
// output:
//   1 1 1

extern "C" int printf(const char*, ...);

int main(int argc, char* argv[]) {
    printf("%d %d %d\n", argc, argv[0] != nullptr, argv[1] == nullptr);
    return 0;
}
