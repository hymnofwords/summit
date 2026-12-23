// Random grids for grid.*: shapes from 1x1 to 7x7, often non-square.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int R = 1 + rng() % 7, C = 1 + rng() % 7;
    cout << R << " " << C << "\n";
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) cout << (int)(rng() % 199) - 99 << (c + 1 < C ? ' ' : '\n');
}
