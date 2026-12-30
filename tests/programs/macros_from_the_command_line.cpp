// -D defines a macro before the first line, and -U takes it away. The order counts.
//
// rows: N1-21, N1-22
// options: -D LIMIT=10 -D FLAG -D "TEXT=\"a text\"" -D GONE=1 -U GONE -U BACK -D BACK=2 -D EMPTY=
// output:
//   10 1 a text
//   BACK is here
//   5
//   the limit is large

extern "C" int printf(const char*, ...);

int main() {
    printf("%d %d %s\n", LIMIT, FLAG, TEXT);
#ifdef GONE
    printf("GONE is still here\n");
#endif
#if BACK == 2
    printf("BACK is here\n");
#endif
    printf("%d\n", EMPTY 5 EMPTY);
#if LIMIT > 5 && FLAG
    printf("the limit is large\n");
#endif
    return 0;
}
