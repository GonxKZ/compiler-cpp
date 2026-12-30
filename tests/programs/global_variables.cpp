// The global variables start with their value, or with zero, before main begins.
//
// rows: N1-18
// output:
//   42 0 -5000000000 171 -2 1 b
//   global changes 42 anges
//   2
//   7 chAnges
//   another

extern "C" int printf(const char*, ...);

int with_value = 40 + 2;
int without_value;
long long wide = -5000000000LL;
unsigned char byte = 0xAB;
short small = -2;
bool flag = 3 > 2;
char letter = 'a' + 1;
const char* text = "global";
char buffer[] = "changes";
int* address = &with_value;
char* inside = &buffer[2];

int next() { return ++without_value; }

int main() {
    printf("%d %d %lld %d %d %d %c\n", with_value, without_value, wide, byte, small, flag, letter);
    printf("%s %s %d %s\n", text, buffer, *address, inside);
    next();
    next();
    printf("%d\n", without_value);
    *address = 7;
    *inside = 'A';
    printf("%d %s\n", with_value, buffer);
    text = "another";
    printf("%s\n", text);
    return 0;
}
