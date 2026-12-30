// Three files that call one another, with names that are repeated because each one is static.
//
// rows: N2-02, N1-18, N1-15
// output:
//   0 1
//   7 7 1001

extern "C" int printf(const char*, ...);

bool is_even(int n);
bool is_odd(int n);
int calls_to_even();
int calls_to_odd();

static int calls = 1000;

static int helper(int value) { return value + calls; }

int main() {
    printf("%d %d\n", is_even(7), is_odd(7));
    printf("%d %d %d\n", calls_to_even(), calls_to_odd(), helper(1));
    return 0;
}
