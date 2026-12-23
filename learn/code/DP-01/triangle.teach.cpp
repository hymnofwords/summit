// Best walk down a triangle, teaching version.
// Input: n, then row i (i = 1..n) with i integers. Start at the top, and from a number step to one of the two
// numbers just below it (same position or the next one). Output the largest sum collected on the way to the bottom row.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long bestDescent(vector<vector<long long>> t) {
    int n = (int)t.size();
    // after the loop body for row r, t[r][c] holds the best sum of a walk that starts at cell (r, c) and goes down
    for (int r = n - 2; r >= 0; --r)
        for (int c = 0; c <= r; ++c)
            t[r][c] += max(t[r + 1][c], t[r + 1][c + 1]);
    return t[0][0];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<long long>> t(n);
    for (int r = 0; r < n; ++r) {
        t[r].resize(r + 1);
        for (auto& x : t[r]) cin >> x;
    }
    cout << bestDescent(t) << "\n";
}
