// The variable exists, but in another space.
//
// error: 11:21

int value = 1;

namespace first {
int other = 2;
}

int main() { return first::value; }
