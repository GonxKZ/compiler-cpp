// A condition can declare a variable, which lives as long as the if or the pass of the loop.
//
// rows: N1-19, N1-17
// output:
//   found 4 in 2
//   1
//   a.b.c. 4
//   3 1
//   2 1

extern "C" int printf(const char*, ...);

int position = 0;

char next(const char* text) { return text[position++]; }

const int* find(const int* values, int count, int wanted) {
    for (int i = 0; i < count; ++i) {
        if (values[i] == wanted) {
            return values + i;
        }
    }
    return nullptr;
}

int main() {
    int values[4] = {3, 1, 4, 1};
    if (const int* found = find(values, 4, 4)) {
        printf("found %d in %d\n", *found, static_cast<int>(found - values));
    }
    if (const int* found = find(values, 4, 5)) {
        printf("it never gets here\n");
    } else {
        // It is still there in the else.
        printf("%d\n", found == nullptr);
    }

    while (char letter = next("abc")) {
        printf("%c.", letter);
    }
    printf(" %d\n", position);

    for (int i = 3; int half = i / 2; --i) {
        printf("%d %d\n", i, half);
    }
    return 0;
}
