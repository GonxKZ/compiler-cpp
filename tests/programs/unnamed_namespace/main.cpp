// What is in a namespace without a name cannot be seen from another file.
//
// rows: N2-04, N2-02
// output:
//   7 130 50

extern "C" int printf(const char*, ...);

namespace {
int state = 5;

int next() { return ++state; }

namespace inner {
int state = 50;
}
}  // namespace

namespace library {
int next();
}

int main() {
    next();
    library::next();
    library::next();
    printf("%d %d %d\n", next(), library::next(), inner::state);
    return 0;
}
