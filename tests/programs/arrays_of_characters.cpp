// A text can also be the value of an array, which then has its own copy.
//
// rows: N1-03, N1-05
// output:
//   abc 4
//   Abc
//   99 0 0
//   xyz
//   0 0
//   one! three 12
//   255 1 0

extern "C" int printf(const char*, ...);

int main() {
    char counted[] = "abc";
    printf("%s %d\n", counted, static_cast<int>(sizeof(counted)));
    counted[0] = 'A';
    printf("%s\n", counted);

    char larger[8] = "abc";
    printf("%d %d %d\n", larger[2], larger[3], larger[7]);
    char letters[3] = {'x', 'y', 'z'};
    printf("%c%c%c\n", letters[0], letters[1], letters[2]);
    char empty[4] = "";
    printf("%d %d\n", empty[0], empty[3]);

    char lines[2][6] = {"one", "three"};
    lines[0][3] = '!';
    lines[0][4] = '\0';
    printf("%s %s %d\n", lines[0], lines[1], static_cast<int>(sizeof(lines)));
    unsigned char bytes[] = "\xFF\x01";
    printf("%d %d %d\n", bytes[0], bytes[1], bytes[2]);
    return 0;
}
