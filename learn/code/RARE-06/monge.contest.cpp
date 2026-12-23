#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// leftmost minimum column of every row of a totally monotone matrix, value(row, col) computed on demand
template <class F>
vector<int> smawk(int rows, int cols, F value) {
    vector<int> best(rows, 0);
    function<void(const vector<int>&, const vector<int>&)> solve = [&](const vector<int>& r, const vector<int>& c) {
        if (r.empty()) return;
        vector<int> keep;                                       // REDUCE: at most one column per row survives
        for (int col : c) {
            while (!keep.empty() && value(r[keep.size() - 1], keep.back()) > value(r[keep.size() - 1], col))
                keep.pop_back();
            if (keep.size() < r.size()) keep.push_back(col);
        }
        vector<int> odd;
        for (size_t i = 1; i < r.size(); i += 2) odd.push_back(r[i]);
        solve(odd, keep);                                       // half the rows
        size_t p = 0;
        for (size_t i = 0; i < r.size(); i += 2) {              // INTERPOLATE: fill the even rows
            int last = i + 1 < r.size() ? best[r[i + 1]] : keep.back();
            int choice = keep[p];
            while (keep[p] != last) {
                ++p;
                if (value(r[i], keep[p]) < value(r[i], choice)) choice = keep[p];
            }
            best[r[i]] = choice;
        }
    };
    vector<int> r(rows), c(cols);
    iota(r.begin(), r.end(), 0), iota(c.begin(), c.end(), 0);
    solve(r, c);
    return best;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<ll>> g(n, vector<ll>(m));
    for (auto& row : g)
        for (ll& x : row) cin >> x;
    for (int c : smawk(n, m, [&](int r, int c) { return g[r][c]; })) cout << c << " ";
    cout << "\n";
}
