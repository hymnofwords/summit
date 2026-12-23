#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 32452843 + 4);
    // a full valid grid from the standard pattern, with shuffled digits, rows inside bands and columns inside stacks
    vector<int> digits(9), rows, cols;
    iota(digits.begin(), digits.end(), 1);
    shuffle(digits.begin(), digits.end(), rng);
    vector<int> bandOrder = {0, 1, 2}, stackOrder = {0, 1, 2};
    shuffle(bandOrder.begin(), bandOrder.end(), rng);
    shuffle(stackOrder.begin(), stackOrder.end(), rng);
    for (int b : bandOrder) { vector<int> in = {0, 1, 2}; shuffle(in.begin(), in.end(), rng); for (int x : in) rows.push_back(b * 3 + x); }
    for (int s : stackOrder) { vector<int> in = {0, 1, 2}; shuffle(in.begin(), in.end(), rng); for (int x : in) cols.push_back(s * 3 + x); }
    int g[9][9];
    for (int r = 0; r < 9; ++r) for (int c = 0; c < 9; ++c) g[r][c] = digits[(3 * (rows[r] % 3) + rows[r] / 3 + cols[c]) % 9];
    int blanks = rng() % 5 == 0 ? rng() % 8 : 5 + rng() % 41;            // 5 to 45 empty cells, sometimes fewer
    vector<int> cells(81);
    iota(cells.begin(), cells.end(), 0);
    shuffle(cells.begin(), cells.end(), rng);
    for (int i = 0; i < blanks; ++i) g[cells[i] / 9][cells[i] % 9] = 0;
    if (rng() % 10 == 0) {                                                // break a rule: copy a digit into its row neighbour
        int r = rng() % 9, c = rng() % 9, c2 = (c + 1 + rng() % 8) % 9;
        if (g[r][c]) g[r][c2] = g[r][c];
    }
    for (int r = 0; r < 9; ++r) { for (int c = 0; c < 9; ++c) putchar(g[r][c] ? '0' + g[r][c] : '.'); putchar('\n'); }
}
