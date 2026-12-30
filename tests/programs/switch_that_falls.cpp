// Without break, a case goes on with the next one, and default can be in any place.
//
// rows: N2-07, N1-19
// output:
//   0 1 2 3
//    default two one two three default two
//   7 0

extern "C" int printf(const char*, ...);

int count_down(int from) {
    int steps = 0;
    switch (from) {
        case 3:
            ++steps;
        case 2:
            ++steps;
        case 1:
            ++steps;
    }
    return steps;
}

void middle(int value) {
    switch (value) {
        case 1:
            printf(" one");
            break;
        default:
            printf(" default");
        case 2:
            printf(" two");
            break;
        case 3:
            printf(" three");
    }
}

// The cases can be inside a loop that is inside the switch.
int copy_by_four(int* to, const int* from, int count) {
    int passes = (count + 3) / 4;
    switch (count % 4) {
        case 0:
            do {
                *to++ = *from++;
                case 3:
                    *to++ = *from++;
                case 2:
                    *to++ = *from++;
                case 1:
                    *to++ = *from++;
            } while (--passes > 0);
    }
    return *(to - 1);
}

int main() {
    printf("%d %d %d %d\n", count_down(0), count_down(1), count_down(2), count_down(3));
    for (int i = 0; i < 5; ++i) {
        middle(i);
    }
    printf("\n");

    int from[7] = {1, 2, 3, 4, 5, 6, 7};
    int to[7] = {};
    printf("%d %d\n", copy_by_four(to, from, 7), to[0]);
    return 0;
}
