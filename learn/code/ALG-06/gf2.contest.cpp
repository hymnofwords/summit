#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// GF(2): row = bitset, bit vars is the right-hand side. Returns free variables, or -1 if inconsistent
constexpr int W = 64;
int solve(vector<bitset<W>> a, int vars) {
    int rows = a.size(), r = 0;
    for (int c = 0; c < vars && r < rows; ++c) {
        int sel = r;
        while (sel < rows && !a[sel][c]) ++sel;
        if (sel == rows) continue;
        swap(a[sel], a[r]);
        for (int i = 0; i < rows; ++i)
            if (i != r && a[i][c]) a[i] ^= a[r];        // one instruction handles 64 columns
        ++r;
    }
    for (int i = r; i < rows; ++i)
        if (a[i][vars]) return -1;
    return vars - r;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<bitset<W>> a(n);
    for (auto& row : a)
        for (int j = 0; j <= m; ++j) {
            int v;
            cin >> v;
            row[j] = v;
        }
    int free = solve(a, m);
    cout << (free < 0 ? 0 : 1LL << free) << "\n";
}
