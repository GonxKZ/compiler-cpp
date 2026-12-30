// The pointer promises not to change what it points to.
//
// error: 5:43

void clear(const int* values) { values[0] = 0; }

int main() {
    int values[2] = {1, 2};
    clear(values);
    return values[0];
}
