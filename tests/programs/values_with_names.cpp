// The members of a structure can be given by their names, in order. The rest are zero.
//
// rows: N2-17, N2-15, N2-16
// output:
//   12 0 7
//   main 4 1 0
//   global 10 0 0 2
//   25

extern "C" int printf(const char*, ...);

struct Size {
    int width;
    int height;
};

struct Window {
    const char* title;
    Size size;
    bool visible;
    int position[2];
};

Window global = {.title = "global", .size = {.width = 10}, .position = {1, 2}};

int area(Size size) { return size.width * size.height; }

int main() {
    Size size{.width = 3, .height = 4};
    Size only_height = {.height = 7};
    printf("%d %d %d\n", area(size), only_height.width, only_height.height);

    Window window = {.title = "main", .size = size, .visible = true};
    printf("%s %d %d %d\n", window.title, window.size.height, window.visible, window.position[1]);
    printf("%s %d %d %d %d\n", global.title, global.size.width, global.size.height, global.visible,
           global.position[1]);
    printf("%d\n", area({.width = 5, .height = 5}));
    return 0;
}
