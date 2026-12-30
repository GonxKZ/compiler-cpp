// A switch goes to the case with the value, or to default, or to nowhere.
//
// rows: N2-07
// output:
//    another Monday Tuesday another another another weekend weekend another
//   1 2 3 4 0
//   1 2 0
//   4294967297

extern "C" int printf(const char*, ...);

const char* name(int day) {
    switch (day) {
        case 0:
            return "Monday";
        case 1:
            return "Tuesday";
        case 5:
        case 6:
            return "weekend";
        default:
            return "another";
    }
}

int far_values(int value) {
    switch (value) {
        case -2147483647 - 1:
            return 1;
        case -1:
            return 2;
        case 1000000:
            return 3;
        case 2147483647:
            return 4;
    }
    return 0;
}

int letter_kind(char letter) {
    int kind = 0;
    switch (letter) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
            kind = 1;
            break;
        case ' ':
            kind = 2;
            break;
    }
    return kind;
}

int main() {
    for (int day = -1; day < 8; ++day) {
        printf(" %s", name(day));
    }
    printf("\n");
    printf("%d %d %d %d %d\n", far_values(-2147483647 - 1), far_values(-1), far_values(1000000),
           far_values(2147483647), far_values(5));
    printf("%d %d %d\n", letter_kind('e'), letter_kind(' '), letter_kind('x'));

    switch (long long wide = 4294967297) {
        case 1:
            printf("it has been cut\n");
            break;
        case 4294967297:
            printf("%lld\n", wide);
            break;
    }
    return 0;
}
