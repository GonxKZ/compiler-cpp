bool is_odd(int n);

static int calls;

static int helper(int value) {
    ++calls;
    return value - 1;
}

bool is_even(int n) { return n == 0 || is_odd(helper(n)); }

int calls_to_even() { return calls; }
