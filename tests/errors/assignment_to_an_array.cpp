// An array cannot be copied with =.
//
// error: 8:7

int main() {
    int a[2] = {1, 2};
    int b[2] = {3, 4};
    a = b;
    return a[0];
}
