// A void* can hold the address of anything, but it has to be converted back to be used.
//
// rows: N1-02, N1-12
// output:
//   42
//   text
//   7 8 9
//   1
//   42

extern "C" int printf(const char*, ...);

void copy_bytes(void* to, const void* from, int count) {
    char* target = static_cast<char*>(to);
    const char* source = static_cast<const char*>(from);
    for (int i = 0; i < count; ++i) {
        target[i] = source[i];
    }
}

void print(void* value, bool is_text) {
    if (is_text) {
        printf("%s\n", static_cast<char*>(value));
    } else {
        printf("%d\n", *static_cast<int*>(value));
    }
}

int main() {
    int number = 42;
    char text[] = "text";
    print(&number, false);
    print(text, true);

    int original[3] = {7, 8, 9};
    int copy[3];
    copy_bytes(copy, original, sizeof(original));
    printf("%d %d %d\n", copy[0], copy[1], copy[2]);

    void* any = nullptr;
    printf("%d\n", any == nullptr);
    any = &number;
    void** place = &any;
    printf("%d\n", *(int*)*place);
    return 0;
}
