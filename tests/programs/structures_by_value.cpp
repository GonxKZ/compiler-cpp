// A structure of 1, 2, 4 or 8 bytes travels in a register, and the others, as an address.
//
// rows: N2-16, N2-15, N2-17, N2-03
// output:
//   1 3 6 -3 1000002 6
//   1005 1

extern "C" int printf(const char*, ...);

struct One {
    char a;
};
struct Two {
    char a, b;
};
struct Three {
    char a, b, c;
};
struct Four {
    short a, b;
};
struct Eight {
    int a, b;
};
struct Twelve {
    int a, b, c;
};
struct Large {
    long long values[5];
};

int sum(One a) { return a.a; }
int sum(Two a) { return a.a + a.b; }
int sum(Three a) { return a.a + a.b + a.c; }
int sum(Four a) { return a.a + a.b; }
int sum(Eight a) { return a.a + a.b; }
int sum(Twelve a) { return a.a + a.b + a.c; }

long long change(Large large) {
    large.values[0] = 1000;
    return large.values[0] + large.values[4];
}

int main() {
    One one = {1};
    Two two = {1, 2};
    Three three = {1, 2, 3};
    Four four = {-1, -2};
    Eight eight = {1000000, 2};
    Twelve twelve = {1, 2, 3};
    printf("%d %d %d %d %d %d\n", sum(one), sum(two), sum(three), sum(four), sum(eight),
           sum(twelve));

    // The function has its own copy.
    Large large = {{1, 2, 3, 4, 5}};
    printf("%lld %lld\n", change(large), large.values[0]);
    return 0;
}
