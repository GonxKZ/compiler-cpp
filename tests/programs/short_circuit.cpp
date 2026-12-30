// What is on the right of && and || only runs if the left has not decided the result.
//
// rows: N1-09
// output:
//   1 = 0
//   1 2 = 0
//   1 2 = 1
//   1 = 1
//   1 = 0
//   1 = 1
//   1 2 3 = 1
//   1 2 3 4 = 0
//   1 2 = 1

extern "C" int printf(const char*, ...);

bool say(int name, bool value) {
    printf("%d ", name);
    return value;
}

int main() {
    printf("= %d\n", say(1, false) && say(2, true));
    printf("= %d\n", say(1, true) && say(2, false));
    printf("= %d\n", say(1, false) || say(2, true));
    printf("= %d\n", say(1, true) || say(2, false));

    printf("= %d\n", say(1, false) && say(2, true) && say(3, true));
    printf("= %d\n", say(1, true) || (say(2, true) && say(3, true)));
    printf("= %d\n", (say(1, true) && say(2, false)) || say(3, true));
    printf("= %d\n", (say(1, false) || say(2, true)) && (say(3, false) || say(4, false)));
    printf("= %d\n", !say(1, true) || !say(2, false));
    return 0;
}
