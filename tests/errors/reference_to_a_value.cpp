// Without const, a reference needs a variable.
//
// error: 8:5

void clear(int& value) { value = 0; }

int main() {
    clear(5);
    return 0;
}
