// Looking for a number in an array that is in order, by halves.
//
// rows: N1-03, N1-19
// output:
//   0 99 7 -1
//   100

extern "C" int printf(const char*, ...);

int search(const int* values, int count, int wanted) {
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (values[middle] == wanted) {
            return middle;
        }
        if (values[middle] < wanted) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

int main() {
    int values[100];
    for (int i = 0; i < 100; ++i) {
        values[i] = i * i;
    }
    printf("%d %d %d %d\n", search(values, 100, 0), search(values, 100, 9801),
           search(values, 100, 49), search(values, 100, 50));
    int found = 0;
    for (int n = 0; n < 10000; ++n) {
        found += search(values, 100, n) >= 0;
    }
    printf("%d\n", found);
    return 0;
}
