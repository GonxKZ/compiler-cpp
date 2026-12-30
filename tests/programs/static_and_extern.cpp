// What static keeps inside the file and what extern announces before it is defined.
//
// rows: N1-18
// output:
//   105
//   6
//   2 1
//   42
//   10

extern "C" int printf(const char*, ...);

extern int later;
static int hidden = 5;
static int calls;
static int count_call();
extern int twice(int value);

int use_later() { return later + hidden; }

int main() {
    printf("%d\n", use_later());
    later = 1;
    printf("%d\n", use_later());
    count_call();
    printf("%d %d\n", count_call(), calls);
    printf("%d\n", twice(21));
    {
        extern int later;
        later += 9;
    }
    printf("%d\n", later);
    return 0;
}

int later = 100;

static int count_call() { return ++calls; }

int twice(int value) { return value * 2; }
