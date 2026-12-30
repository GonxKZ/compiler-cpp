#pragma once

inline int square(int value) { return value * value; }

inline int count() {
    static int calls = 0;
    return ++calls;
}
