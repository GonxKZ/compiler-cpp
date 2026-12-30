// A class with what it hides and what it offers.
//
// unsupported: 5 clases con métodos

class Counter {
public:
    void add(int amount) { total += amount; }
    int value() const { return total; }

private:
    int total = 0;
};

int main() {
    Counter counter;
    counter.add(5);
    return counter.value();
}
