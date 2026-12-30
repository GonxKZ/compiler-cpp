// Giving back the memory of an array that another function has asked for.
//
// unsupported: 8 new y delete

extern int* values;

void clear() {
    delete[] values;
    values = nullptr;
}
