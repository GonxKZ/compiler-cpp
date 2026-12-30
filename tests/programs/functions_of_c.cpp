// Functions of the C library, declared one by one and in a block.
//
// rows: N1-16
// output:
//   puts() ends the line
//   6 0 1
//   5 5 X
//   0 3 10
//   7 and text 10

extern "C" int printf(const char*, ...);

extern "C" {
unsigned long long strlen(const char*);
int strcmp(const char*, const char*);
int abs(int);
int toupper(int);
int puts(const char*);
void* malloc(unsigned long long);
void free(void*);
void* memset(void*, int, unsigned long long);
int sprintf(char*, const char*, ...);
}

int main() {
    puts("puts() ends the line");
    printf("%llu %d %d\n", strlen("length"), strcmp("same", "same"), strcmp("a", "b") < 0);
    printf("%d %d %c\n", abs(-5), abs(5), toupper('x'));

    int* values = static_cast<int*>(malloc(5 * sizeof(int)));
    memset(values, 0, 5 * sizeof(int));
    for (int i = 1; i < 5; ++i) {
        values[i] = values[i - 1] + i;
    }
    printf("%d %d %d\n", values[0], values[2], values[4]);
    free(values);

    char buffer[40];
    int count = sprintf(buffer, "%d and %s", 7, "text");
    printf("%s %d\n", buffer, count);
    return 0;
}
