// Peaceful kings, teaching version.
// Input: r and c, the size of a chessboard. Kings attack all eight neighbouring squares. Output the largest number of
// kings that can stand on the board without attacking each other.
#include <iostream>
using namespace std;
// [region solve]
long long mostKings(long long rows, long long cols) {
    // Cut the board into 2 x 2 blocks (a partial block at an edge counts as a block). One block can hold at most one
    // king, because any two squares of a block are neighbours. One king per block is possible: use the top-left square
    // of every block, which leaves a gap between any two kings.
    return ((rows + 1) / 2) * ((cols + 1) / 2);
}
// [endregion]

int main() {
    long long r, c;
    cin >> r >> c;
    cout << mostKings(r, c) << "\n";
}
