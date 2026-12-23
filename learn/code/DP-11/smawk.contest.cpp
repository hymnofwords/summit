#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// leftmost minimum of every row of a totally monotone n x m matrix, with O(n + m) lookups
template <class F>
void smawk(vector<int> rows, vector<int> cols, F at, vector<int>& arg) {
    if (rows.empty()) return;
    vector<int> keep;                                     // REDUCE: at most one column per row survives
    for (int c : cols) {
        while (!keep.empty() && at(rows[keep.size() - 1], keep.back()) > at(rows[keep.size() - 1], c)) keep.pop_back();
        if (keep.size() < rows.size()) keep.push_back(c);
    }
    vector<int> odd;
    for (int i = 1; i < (int)rows.size(); i += 2) odd.push_back(rows[i]);
    smawk(odd, keep, at, arg);                            // solve every second row
    int p = 0;
    for (int i = 0; i < (int)rows.size(); i += 2) {       // fill the rest between its neighbours
        int stop = i + 1 < (int)rows.size() ? arg[rows[i + 1]] : keep.back();
        int best = keep[p];
        while (keep[p] != stop) {
            ++p;
            if (at(rows[i], keep[p]) < at(rows[i], best)) best = keep[p];
        }
        arg[rows[i]] = best;
    }
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> x(n), y(m);
    for (ll& v : x) cin >> v;
    for (ll& v : y) cin >> v;
    auto at = [&](int r, int c) { return (x[r] - y[c]) * (x[r] - y[c]); };   // x, y sorted: a Monge matrix
    vector<int> rows(n), cols(m), arg(n);
    iota(rows.begin(), rows.end(), 0);
    iota(cols.begin(), cols.end(), 0);
    smawk(rows, cols, at, arg);
    for (int r = 0; r < n; ++r) cout << arg[r] << " ";
    cout << "\n";
}
