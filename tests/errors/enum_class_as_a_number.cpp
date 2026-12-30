// The names of an enum class need a conversion to become numbers.
//
// error: 8:9

enum class Color { RED, GREEN };

int main() {
    int value = Color::GREEN;
    return value;
}
