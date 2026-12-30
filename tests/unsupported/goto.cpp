// Leaving two loops at once.
//
// unsupported: 11 goto

int main() {
    int found = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (i * j == 6) {
                found = i;
                goto end;
            }
        }
    }
end:
    return found;
}
