// The exit code can be the result of a function, and exit() ends the program from any place.
//
// rows: N1-14, N1-16
// exit: 42
// output:
//   leaving

extern "C" int printf(const char*, ...);
extern "C" void exit(int);

int leave(int code) {
    printf("leaving\n");
    if (code > 40) {
        exit(code + 1);
    }
    return code;
}

int main() { return leave(41); }
