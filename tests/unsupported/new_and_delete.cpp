// Asking for memory for an int and giving it back.
//
// unsupported: 6 new y delete

int main() {
    int* value = new int(5);
    int result = *value;
    delete value;
    return result;
}
