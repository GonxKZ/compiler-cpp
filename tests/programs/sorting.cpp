// Two ways to put an array in order, which have to agree.
//
// rows: N1-03, N1-14, N1-19
// output:
//    -50 -3 -3 0 1 2 6 7 7 8 9 100
//   0 differences

extern "C" int printf(const char*, ...);

void bubble_sort(int* values, int count) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 1; i < count; ++i) {
            if (values[i - 1] > values[i]) {
                int kept = values[i];
                values[i] = values[i - 1];
                values[i - 1] = kept;
                changed = true;
            }
        }
    }
}

void quick_sort(int* values, int first, int last) {
    if (first >= last) {
        return;
    }
    int pivot = values[first + (last - first) / 2];
    int i = first;
    int j = last;
    while (i <= j) {
        while (values[i] < pivot) {
            ++i;
        }
        while (values[j] > pivot) {
            --j;
        }
        if (i <= j) {
            int kept = values[i];
            values[i++] = values[j];
            values[j--] = kept;
        }
    }
    quick_sort(values, first, j);
    quick_sort(values, i, last);
}

int main() {
    int a[12] = {9, -3, 7, 7, 0, 100, -50, 2, 8, 1, -3, 6};
    int b[12];
    for (int i = 0; i < 12; ++i) {
        b[i] = a[i];
    }
    bubble_sort(a, 12);
    quick_sort(b, 0, 11);
    int differences = 0;
    for (int i = 0; i < 12; ++i) {
        printf(" %d", a[i]);
        differences += a[i] != b[i];
    }
    printf("\n%d differences\n", differences);
    return 0;
}
