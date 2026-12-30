// Conditions one after another and inside others. An else belongs to the closest if.
//
// rows: N1-19
// output:
//   negative zero small large
//   0 0 2 1
//   3
//   three or four

extern "C" int printf(const char*, ...);

const char* size(int value) {
    if (value < 0) {
        return "negative";
    } else if (value == 0) {
        return "zero";
    } else if (value < 10) {
        return "small";
    } else {
        return "large";
    }
}

int closest(int a, int b) {
    int result = 0;
    if (a)
        if (b)
            result = 1;
        else
            result = 2;
    return result;
}

int main() {
    printf("%s %s %s %s\n", size(-5), size(0), size(5), size(50));
    printf("%d %d %d %d\n", closest(0, 0), closest(0, 1), closest(1, 0), closest(1, 1));

    int count = 0;
    if (count = 3) {
        printf("%d\n", count);
    }
    if (count == 4) {
        printf("it never gets here\n");
    }
    if (count > 1 && count < 5) {
        if (count != 2) {
            printf("three or four\n");
        }
    }
    if (count)
        ;
    else
        printf("it never gets here\n");
    return 0;
}
