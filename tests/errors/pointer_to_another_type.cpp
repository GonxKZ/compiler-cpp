// A pointer to int does not become a pointer to char on its own.
//
// error: 7:11

int main() {
    int value = 5;
    char* bytes = &value;
    return *bytes;
}
