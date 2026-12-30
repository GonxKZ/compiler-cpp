// Two pointers can be subtracted, but not added.
//
// error: 9:25

int main() {
    int values[4] = {1, 2, 3, 4};
    int* first = values;
    int* last = values + 3;
    int* middle = first + last;
    return *middle;
}
