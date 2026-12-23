#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// split into exactly k blocks, minimise the sum of squared block sums (all values >= 0)
ll splitCost(const vector<ll>& a, int k) {
    int n = a.size();
    vector<ll> p(n + 1, 0);
    for (int i = 0; i < n; ++i) p[i + 1] = p[i] + a[i];
    const ll INF = LLONG_MAX / 4;
    vector<ll> prev(n + 1, INF), cur(n + 1, INF);
    prev[0] = 0;
    function<void(int, int, int, int)> solve = [&](int lo, int hi, int optLo, int optHi) {
        if (lo > hi) return;
        int mid = (lo + hi) / 2, best = optLo;
        cur[mid] = INF;
        for (int j = optLo; j <= min(mid - 1, optHi); ++j) {
            ll value = prev[j] + (p[mid] - p[j]) * (p[mid] - p[j]);
            if (value < cur[mid]) cur[mid] = value, best = j;
        }
        solve(lo, mid - 1, optLo, best);                  // best split only moves right
        solve(mid + 1, hi, best, optHi);
    };
    for (int g = 1; g <= k; ++g) {
        fill(cur.begin(), cur.end(), INF);
        solve(g, n, g - 1, n - 1);
        prev = cur;
    }
    return prev[n];
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& y : a) cin >> y;
    cout << splitCost(a, k) << "\n";
}
