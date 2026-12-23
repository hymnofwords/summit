#include <bits/stdc++.h>
using namespace std;
int main() {
    int rows, cols;
    cin >> rows >> cols;
    vector<string> grid(rows);
    for (auto& s : grid) cin >> s;
    vector<long long> d(rows * cols, LLONG_MAX / 4);
    d[0] = 0;
    for (int round = 0; round < rows * cols; ++round)
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == '#') continue;
                int w = grid[r][c] - '0';
                if (r) d[r * cols + c] = min(d[r * cols + c], d[(r - 1) * cols + c] + w);
                if (c) d[r * cols + c] = min(d[r * cols + c], d[r * cols + c - 1] + w);
                if (r + 1 < rows) d[r * cols + c] = min(d[r * cols + c], d[(r + 1) * cols + c] + w);
                if (c + 1 < cols) d[r * cols + c] = min(d[r * cols + c], d[r * cols + c + 1] + w);
                d[0] = 0;
            }
    long long x = d[rows * cols - 1];
    cout << (x >= LLONG_MAX / 8 ? -1 : x) << "\n";
}
