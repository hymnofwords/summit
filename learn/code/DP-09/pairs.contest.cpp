#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// k consecutive blocks, a block costs the number of pairs of equal values inside it
struct EqualPairs {
    vector<int> a, seen;
    int l = 0, r = 0;                       // the window is a[l .. r-1]
    ll pairs = 0;
    EqualPairs(const vector<int>& v) : a(v), seen(v.size() + 1, 0) {}      // values are 1..n
    ll cost(int from, int to) {             // block a[from .. to-1]
        while (l > from) pairs += seen[a.at(--l)]++;
        while (r < to) pairs += seen[a.at(r++)]++;
        while (l < from) pairs -= --seen[a.at(l++)];
        while (r > to) pairs -= --seen[a.at(--r)];
        return pairs;
    }
};
void solve(int lo, int hi, int optLo, int optHi, const vector<ll>& prev, vector<ll>& cur, EqualPairs& w) {
    if (lo > hi) return;
    int mid = (lo + hi) / 2, best = optLo;
    cur[mid] = LLONG_MAX;
    for (int j = optLo; j <= min(optHi, mid - 1); ++j) {
        ll value = prev[j] + w.cost(j, mid);
        if (value < cur[mid]) cur[mid] = value, best = j;
    }
    solve(lo, mid - 1, optLo, best, prev, cur, w);
    solve(mid + 1, hi, best, optHi, prev, cur, w);
}
ll fewestPairs(const vector<int>& a, int k) {
    int n = a.size();
    EqualPairs w(a);
    vector<ll> prev(n + 1, 0), cur(n + 1, 0);
    for (int i = 1; i <= n; ++i) prev[i] = w.cost(0, i);            // one block
    for (int t = 2; t <= k; ++t) {
        solve(t, n, t - 1, n - 1, prev, cur, w);
        prev = cur;
    }
    return prev[n];
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << fewestPairs(a, k) << "\n";
}
