namespace {
int state = 100;

int next() {
    state += 10;
    return state;
}
}  // namespace

namespace library {
int next() { return ::next(); }
}  // namespace library
