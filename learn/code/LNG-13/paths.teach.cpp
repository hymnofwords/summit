#include <bits/stdc++.h>
using namespace std;

// Right/down paths in a grid with blocked cells, keeping one row in memory.
int main() {
    const long long MOD = 1'000'000'007;
    int rows, cols;
    cin >> rows >> cols;
    vector<long long> row(cols, 0);
    row[0] = 1;
    for (int r = 0; r < rows; ++r) {
        string s;
        cin >> s;
        for (int c = 0; c < cols; ++c) {
            if (s[c] == '#') row[c] = 0;
            else if (c > 0) row[c] = (row[c] + row[c - 1]) % MOD;
        }
    }
    cout << row[cols - 1] << "\n";
}
