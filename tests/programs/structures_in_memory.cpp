// Where each member goes: in a multiple of its size, with gaps, and with one at the end if needed.
//
// rows: N2-15, N1-11
// output:
//   4 8 16 24
//   32 16 3
//   2 8 19 24 32
//   1

extern "C" int printf(const char*, ...);

struct Gaps {
    char a;
    int b;
    char c;
    long long d;
    char e;
};

struct Packed {
    long long d;
    int b;
    char a, c, e;
};

struct Bytes {
    char bytes[3];
};

struct Mixed {
    short a;
    Bytes b;
    int* c;
    Bytes d[2];
    long e;
};

struct Empty {};

int main() {
    Gaps gaps;
    char* start = reinterpret_cast<char*>(&gaps);
    printf("%d %d %d %d\n", static_cast<int>(reinterpret_cast<char*>(&gaps.b) - start),
           static_cast<int>(&gaps.c - start),
           static_cast<int>(reinterpret_cast<char*>(&gaps.d) - start),
           static_cast<int>(&gaps.e - start));
    printf("%d %d %d\n", static_cast<int>(sizeof(Gaps)), static_cast<int>(sizeof(Packed)),
           static_cast<int>(sizeof(Bytes)));

    Mixed mixed[2];
    char* first = reinterpret_cast<char*>(&mixed[0]);
    printf("%d %d %d %d %d\n", static_cast<int>(mixed[0].b.bytes - first),
           static_cast<int>(reinterpret_cast<char*>(&mixed[0].c) - first),
           static_cast<int>(mixed[0].d[1].bytes - first),
           static_cast<int>(reinterpret_cast<char*>(&mixed[0].e) - first),
           static_cast<int>(reinterpret_cast<char*>(&mixed[1]) - first));
    printf("%d\n", static_cast<int>(sizeof(Empty)));
    return 0;
}
