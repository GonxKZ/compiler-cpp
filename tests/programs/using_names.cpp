// using brings one name, or all the ones of a space, to where it is written.
//
// rows: N2-04, N2-03
// output:
//   50
//   9 12
//   25 4 10
//   36 -1
//   0

extern "C" int printf(const char*, ...);

namespace shapes {
const int SIDES = 4;

int area(int side) { return side * side; }

int area(int width, int height) { return width * height; }

namespace units {
int to_millimetres(int value) { return value * 10; }
}  // namespace units
}  // namespace shapes

namespace prices {
const int SIDES = 0;

int area(const char*) { return -1; }
}  // namespace prices

using shapes::units::to_millimetres;

int main() {
    printf("%d\n", to_millimetres(5));
    {
        using shapes::area;
        printf("%d %d\n", area(3), area(3, 4));
    }
    {
        using namespace shapes;
        printf("%d %d %d\n", area(5), SIDES, units::to_millimetres(1));
    }
    {
        // The two spaces have area(), and the arguments choose.
        using namespace shapes;
        using namespace prices;
        printf("%d %d\n", area(6), area("text"));
    }
    using namespace prices;
    printf("%d\n", SIDES);
    return 0;
}
