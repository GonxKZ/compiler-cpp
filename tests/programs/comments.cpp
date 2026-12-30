// The two kinds of comments, in the places where they are easy to confuse.
//
// rows: N1-23
// output:
//   2
//   // this is a text /* and this too */
//   one
//   two
//   3
//   14
//   /*

// clang-format off

extern "C" int printf(const char*, ...);

/* One of
   several lines. */
int /* between two words */ value /**/ = /* 1 */ 2; /***/

int divide(int a, int* b) {
    return a / *b;  // If the space is missing, a comment starts here.
}

int main() {
    printf("%d\n", value);
    printf("// this is a text /* and this too */\n");
    /* // */ printf("one\n");
    // /* the one below is not inside a comment
    printf("two\n");
    // */
    int three = 3;
    printf("%d\n", divide(9, &three));
    int/* a comment is a space */four = 4;
    printf("%d\n", 10 -/* the sign of the number */-four);
    printf("%c%c\n", '/', '*');
    return 0; /* The file ends right after this. */ }
