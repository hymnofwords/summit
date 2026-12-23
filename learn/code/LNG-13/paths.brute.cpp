#include <bits/stdc++.h>
using namespace std;

int main() {
    int rows, cols;
    cin >> rows >> cols;
    vector<string> g(rows);
    for (auto& s : g) cin >> s;
    vector<vector<long long>> ways(rows, vector<long long>(cols));
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            if (g[r][c] == '#') continue;
            if (r == 0 && c == 0) { ways[r][c] = 1; continue; }
            if (r > 0) ways[r][c] += ways[r - 1][c];
            if (c > 0) ways[r][c] += ways[r][c - 1];
            ways[r][c] %= 1'000'000'007;
        }
    cout << ways[rows - 1][cols - 1] << "\n";
}
