// A member that has a value if nobody gives it another.
//
// unsupported: 7 valores por defecto de los miembros

struct Options {
    int level;
    int limit = 20;
};

int main() {
    Options options = {1};
    return options.limit;
}
