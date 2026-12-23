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
// c[k] = min over i + j = k of a[i] + b[j]; a is ANY array, b is convex
vector<ll> arbitraryPlusConvex(const vector<ll>& a, const vector<ll>& b) {
    int n = a.size(), m = b.size();
    const ll BIG = 10'000'000'000'000LL;                        // steeper than every real slope
    auto extended = [&](int t) {                                // b continued convexly outside [0, m)
        if (t < 0) return b[0] + BIG * -t;
        if (t >= m) return b[m - 1] + BIG * (t - m + 1);
        return b[t];
    };
    auto value = [&](int k, int i) { return a[i] + extended(k - i); };
    vector<int> arg = smawk(n + m - 1, n, value);
    vector<ll> c(n + m - 1);
    for (int k = 0; k < n + m - 1; ++k) c[k] = value(k, arg[k]);
    return c;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    for (ll x : arbitraryPlusConvex(a, b)) cout << x << " ";
    cout << "\n";
}
