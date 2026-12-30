// The names of an enum class are inside it, and they do not become numbers on their own.
//
// rows: N2-06, N2-03
// output:
//   2
//   1 1
//   3 2
//   5000000000
//   direction number
//   3 1

extern "C" int printf(const char*, ...);

enum class Direction { NORTH, EAST, SOUTH, WEST };

enum class Flag : unsigned short { NONE = 0, READ = 1, WRITE = 2, ALL = READ | WRITE };

enum class Wide : long long { LARGE = 5000000000 };

const char* describe(Direction) { return "direction"; }
const char* describe(int) { return "number"; }

Direction turn_right(Direction direction) {
    return static_cast<Direction>((static_cast<int>(direction) + 1) % 4);
}

int main() {
    Direction direction = Direction::SOUTH;
    printf("%d\n", static_cast<int>(direction));
    direction = turn_right(turn_right(direction));
    printf("%d %d\n", direction == Direction::NORTH, direction < Direction::EAST);

    printf("%d %d\n", static_cast<int>(Flag::ALL), static_cast<int>(sizeof(Flag)));
    printf("%lld\n", static_cast<long long>(Wide::LARGE));
    printf("%s %s\n", describe(direction), describe(0));

    using enum Direction;
    printf("%d %d\n", static_cast<int>(WEST), EAST == Direction::EAST);
    return 0;
}
