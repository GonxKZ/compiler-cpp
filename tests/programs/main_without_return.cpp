// main is the only function that can end without return, and then the exit code is 0.
//
// rows: N1-14
// output:
//   the end

extern "C" int printf(const char*, ...);

int main() {
    // The number of characters that printf() writes, 8, must not become the exit code.
    printf("the end\n");
}
