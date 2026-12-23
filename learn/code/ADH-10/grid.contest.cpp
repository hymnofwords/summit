#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// numbers 1..n*n so that no two neighbouring cells hold consecutive numbers
vector<vector<int>> spread(int n) {
    if (n == 2) return {};
    vector<vector<int>> g(n, vector<int>(n));
    int next = 1;
    for (int colour = 0; colour < 2; ++colour)
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c)
                if ((r + c) % 2 == colour) g[r][c] = next++;     // one colour, then the other
    return g;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    auto g = spread(n);
    if (g.empty()) { cout << "NO\n"; return 0; }
    set<int> seen;
    bool ok = true;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) {
            seen.insert(g[r][c]);
            if (r + 1 < n) ok &= abs(g[r][c] - g[r + 1][c]) != 1;
            if (c + 1 < n) ok &= abs(g[r][c] - g[r][c + 1]) != 1;
        }
    ok &= (int)seen.size() == n * n && *seen.begin() == 1 && *seen.rbegin() == n * n;
    cout << (ok ? "YES" : "BAD") << "\n";
}
