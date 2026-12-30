// Tables of texts and of pointers to variables.
//
// rows: N1-03, N1-02, N1-05
// output:
//   Monday n
//   Thursday u
//   Sunday n
//   3 2 30
//   3
//   2 5
//   3 3

extern "C" int printf(const char*, ...);

const char* day_name(int day) {
    const char* names[7] = {"Monday", "Tuesday",  "Wednesday", "Thursday",
                            "Friday", "Saturday", "Sunday"};
    return names[day];
}

int main() {
    for (int day = 0; day < 7; day += 3) {
        printf("%s %c\n", day_name(day), day_name(day)[2]);
    }

    int a = 1;
    int b = 2;
    int c = 3;
    int* places[] = {&c, &a, &b};
    *places[0] = 30;
    *places[1] += *places[2];
    printf("%d %d %d\n", a, b, c);
    printf("%d\n", static_cast<int>(sizeof(places) / sizeof(places[0])));

    int first_row[2] = {1, 2};
    int second_row[3] = {3, 4, 5};
    int* rows[2] = {first_row, second_row};
    printf("%d %d\n", rows[0][1], rows[1][2]);
    int** p = rows;
    printf("%d %d\n", *p[1], **(p + 1));
    return 0;
}
