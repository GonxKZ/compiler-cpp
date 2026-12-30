// A structure keeps several values together, and each variable has its own.
//
// rows: N2-15
// output:
//   1 2 10 2
//   6 -3
//   10 2
//   A 5000000000 1
//   5000000001 77

extern "C" int printf(const char*, ...);

struct Point {
    int x;
    int y;
};

struct Person {
    char name[8];
    long long identifier;
    bool active;
};

void move(Point* point, int x, int y) {
    point->x += x;
    point->y += y;
}

int main() {
    Point a;
    a.x = 1;
    a.y = 2;
    Point b = a;
    b.x = 10;
    printf("%d %d %d %d\n", a.x, a.y, b.x, b.y);
    move(&a, 5, -5);
    printf("%d %d\n", a.x, a.y);
    a = b;
    printf("%d %d\n", a.x, a.y);

    Person person;
    person.name[0] = 'A';
    person.name[1] = '\0';
    person.identifier = 5000000000;
    person.active = true;
    Person* pointer = &person;
    printf("%s %lld %d\n", pointer->name, (*pointer).identifier, pointer->active);
    ++pointer->identifier;
    int* inside = &b.y;
    *inside = 77;
    printf("%lld %d\n", person.identifier, b.y);
    return 0;
}
