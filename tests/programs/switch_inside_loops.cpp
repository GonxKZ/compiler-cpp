// In a switch, break ends the switch, but continue belongs to the loop around it.
//
// rows: N2-07, N1-19
// output:
//   1 2 3 6 6 8 8 7 = 7
//   1 = -1

extern "C" int printf(const char*, ...);

int run(const char* program) {
    int value = 0;
    int depth = 0;
    for (const char* step = program; *step; ++step) {
        switch (*step) {
            case ' ':
                continue;
            case '+':
                ++value;
                break;
            case '-':
                --value;
                break;
            case '(':
            case ')': {
                int change = *step == '(' ? 1 : -1;
                depth += change;
                break;
            }
            case '2':
                switch (depth) {
                    case 0:
                        value *= 2;
                        break;
                    default:
                        value += 2;
                }
                break;
            default:
                return -1;
        }
        printf("%d ", value);
    }
    return value;
}

int main() {
    printf("= %d\n", run("+++ 2 (2) -"));
    printf("= %d\n", run("+?+"));
    return 0;
}
