// A backslash at the end of a line joins it to the next one, wherever it is.
//
// rows: N1-23, N1-21, N1-05
// output:
//   123
//   a text in two lines
//   30 5
//   operators

// clang-format off

extern "C" int printf(const char*, ...);

#define TWO_LINES 10 + \
    20

#def\
ine CUT 5

// This comment goes on \
int hidden = 1;

int main() {
    int val\
ue = 1\
23;
    printf("%d\n", value);
    printf("a text in \
two lines\n");
    printf("%d %d\n", TWO_LINES, CUT);
    if (value =\
= 123 &\
& true) {
        printf("operators\n");
    }
    /\
/ this is a comment too
    /\
* and this *\
/
    ret\
urn 0;
}
