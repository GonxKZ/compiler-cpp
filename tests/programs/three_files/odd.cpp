bool is_even(int n);

// A global constant is also private to its file, although nobody writes static.
const int STEP = 1;
static int calls;

static int helper(int value) {
    calls += STEP;
    return value - STEP;
}

bool is_odd(int n) { return n != 0 && is_even(helper(n)); }

int calls_to_odd() { return calls; }
