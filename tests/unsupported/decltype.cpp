// The type of another variable.
//
// unsupported: 7 decltype

int main() {
    long long wide = 5;
    decltype(wide) other = wide * 2;
    return other == 10;
}
