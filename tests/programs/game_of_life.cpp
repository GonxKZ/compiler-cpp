// Four generations of a figure that moves, on a board whose edges are joined.
//
// rows: N1-03, N1-08, N1-19
// output:
//   ......
//   ..#...
//   ...#..
//   .###..
//   ......
//   ......

extern "C" int printf(const char*, ...);

const int SIZE = 6;

int neighbours(const bool board[SIZE][SIZE], int row, int column) {
    int count = 0;
    for (int down = -1; down <= 1; ++down) {
        for (int right = -1; right <= 1; ++right) {
            if (down != 0 || right != 0) {
                count += board[(row + down + SIZE) % SIZE][(column + right + SIZE) % SIZE];
            }
        }
    }
    return count;
}

void print(const bool board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            printf("%c", board[row][column] ? '#' : '.');
        }
        printf("\n");
    }
}

int main() {
    bool board[SIZE][SIZE] = {{false, true}, {false, false, true}, {true, true, true}};
    for (int generation = 0; generation < 4; ++generation) {
        bool next[SIZE][SIZE];
        for (int row = 0; row < SIZE; ++row) {
            for (int column = 0; column < SIZE; ++column) {
                int count = neighbours(board, row, column);
                next[row][column] = count == 3 || (count == 2 && board[row][column]);
            }
        }
        for (int row = 0; row < SIZE; ++row) {
            for (int column = 0; column < SIZE; ++column) {
                board[row][column] = next[row][column];
            }
        }
    }
    print(board);
    return 0;
}
