// In a raw text, a backslash is a backslash and a line can end inside.
//
// rows: N1-05
// output:
//   C:\new\table
//   "quoted" and \n
//   first line
//   second line
//   a ")" b
//   joined 	with a common one
//   3
//   // this is not a comment /* nor this

extern "C" int printf(const char*, ...);

int main() {
    printf("%s\n", R"(C:\new\table)");
    printf("%s\n", R"("quoted" and \n)");
    printf("%s\n", R"(first line
second line)");
    // With a word before the parenthesis, the text can have )" inside.
    printf("%s\n", R"end(a ")" b)end");
    printf("%s", R"(joined )"
                 "\twith a common one\n");
    printf("%d\n", static_cast<int>(sizeof(R"(\n)")));
    printf("%s\n", R"(// this is not a comment /* nor this)");
    return 0;
}
