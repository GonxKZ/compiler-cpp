// Members that take less than a byte.
//
// unsupported: 6 campos de bits

struct Date {
    unsigned int day : 5;
    unsigned int month : 4;
};

int main() {
    Date date = {31, 12};
    return date.day + date.month;
}
