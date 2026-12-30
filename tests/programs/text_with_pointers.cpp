// The functions for texts, written with pointers as in the first books of C.
//
// rows: N1-02, N1-03, N1-10, N1-19
// output:
//   hello, world 12
//   1 0 1
//   world
//   1
//   0 1

extern "C" int printf(const char*, ...);

int length(const char* text) {
    const char* p = text;
    while (*p) {
        p++;
    }
    return static_cast<int>(p - text);
}

void copy(char* to, const char* from) {
    while ((*to++ = *from++)) {
    }
}

int compare(const char* a, const char* b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a - *b;
}

void append(char* to, const char* from) { copy(to + length(to), from); }

const char* find(const char* text, char letter) {
    for (; *text; ++text) {
        if (*text == letter) {
            return text;
        }
    }
    return nullptr;
}

int main() {
    char buffer[32];
    copy(buffer, "hello");
    append(buffer, ", ");
    append(buffer, "world");
    printf("%s %d\n", buffer, length(buffer));
    printf("%d %d %d\n", compare("abc", "abd") < 0, compare("abc", "abc"), compare("b", "a") > 0);
    printf("%s\n", find(buffer, 'w'));
    printf("%d\n", find(buffer, 'z') == nullptr);
    printf("%d %d\n", length(""), compare("", "a") < 0);
    return 0;
}
