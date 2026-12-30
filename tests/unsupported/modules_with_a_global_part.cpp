// A module that starts with the part that is outside it.
//
// unsupported: 5 módulos

module;

extern "C" int printf(const char*, ...);

export module greeting;

export void greet() { printf("hello\n"); }
