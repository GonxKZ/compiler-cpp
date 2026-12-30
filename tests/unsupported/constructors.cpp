// A structure that prepares itself, and that does something when it ends.
//
// unsupported: 10 clases con métodos

int alive = 0;

struct Guest {
    int number;

    Guest(int value) : number(value) { ++alive; }
    ~Guest() { --alive; }
};

int main() {
    {
        Guest guest(5);
    }
    return alive;
}
