// The variable ended with the block where it was.
//
// error: 10:12

int main() {
    {
        int inside = 1;
        ++inside;
    }
    return inside;
}
