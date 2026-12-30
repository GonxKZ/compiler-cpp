// typedef and using give another name to a type, not another type.
//
// rows: N2-09
// output:
//   0
//   6 24
//   6 4000000006
//   4464 name

extern "C" int printf(const char*, ...);

typedef unsigned char Byte;
typedef int Row[3];
typedef int *Pointer, Number;
using Count = unsigned long long;
using Text = const char*;
using Table = Row[2];

Count add(Count total, Number value) { return total + value; }

int main() {
    Byte byte = 255;
    ++byte;
    printf("%d\n", byte);

    Table table;
    for (int i = 0; i < 6; ++i) {
        table[i / 3][i % 3] = i + 1;
    }
    Row* second = &table[1];
    printf("%d %d\n", (*second)[2], static_cast<int>(sizeof(Table)));

    Number number = 5;
    Pointer pointer = &number;
    // The const goes with the pointer, not with what it points to.
    const Pointer fixed = pointer;
    *fixed = 6;
    printf("%d %llu\n", number, add(4000000000, number));

    using Local = short;
    Local small = static_cast<Local>(70000);
    Text text = "name";
    printf("%d %s\n", small, text);
    return 0;
}
