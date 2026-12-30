#include "counter.h"

int total = 1;
static int last_value;
int* last = &last_value;
extern const char* const NAMES[2] = {"first", "second"};

int add(int value) {
    last_value = value;
    return total += value;
}
