// A constant that depends on a type.
//
// unsupported: 5 plantillas

template <typename T>
constexpr bool is_pointer = false;

template <typename T>
constexpr bool is_pointer<T*> = true;

int main() { return is_pointer<int*> && !is_pointer<int>; }
