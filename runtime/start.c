/* What a program needs besides its own code when it is linked without the libraries of Visual
   Studio. The C library is msvcrt.dll, which comes with Windows. */

int main(int argc, char** argv, char** environment);

/* The part of msvcrt.dll that starts a program. No header has it. */
enum { CONSOLE_PROGRAM = 1 };
__declspec(dllimport) void __set_app_type(int type);
__declspec(dllimport) int __getmainargs(int* argc, char*** argv, char*** environment,
                                        int expand_wildcards, int* new_mode);
__declspec(dllimport) __declspec(noreturn) void exit(int code);

/* The first function of the program. lld-link looks for this name. */
__declspec(noreturn) void mainCRTStartup(void) {
    int argc;
    char** argv;
    char** environment;
    int new_mode = 0;
    __set_app_type(CONSOLE_PROGRAM);
    __getmainargs(&argc, &argv, &environment, 0, &new_mode);
    /* exit() writes what printf() still keeps in memory. */
    exit(main(argc, argv, environment));
}

/* A compiler for Windows asks for this symbol if the program has a float or a double. */
int _fltused = 0x9875;

/* The functions with more than a page of local variables call it with the size in RAX before
   they make room for them. Windows adds one page at a time to the stack, when somebody touches
   the one that comes next, so this touches them in order. It can only change R10 and R11:
   https://learn.microsoft.com/cpp/build/prolog-and-epilog */
__attribute__((naked)) void __chkstk(void) {
    __asm__(
        "leaq 8(%rsp), %r10\n" /* where the stack was before the call */
        "movq %rax, %r11\n"
        "1:\n"
        "cmpq $0x1000, %r11\n"
        "jbe 2f\n"
        "subq $0x1000, %r10\n"
        "testb $0, (%r10)\n"
        "subq $0x1000, %r11\n"
        "jmp 1b\n"
        "2:\n"
        "subq %r11, %r10\n"
        "testb $0, (%r10)\n"
        "retq\n");
}
