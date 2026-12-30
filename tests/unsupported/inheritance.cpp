// A structure that starts with everything that another one has.
//
// unsupported: 9 herencia

struct Animal {
    int legs;
};

struct Dog : Animal {
    int age;
};

int main() {
    Dog dog;
    dog.legs = 4;
    dog.age = 3;
    return dog.legs + dog.age;
}
