// A const variable keeps its first value.
//
// error: 7:11

int main() {
    const int limit = 10;
    limit = 20;
    return limit;
}
