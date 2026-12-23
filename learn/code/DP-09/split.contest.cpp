#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// k consecutive blocks, a block costs (its sum)^2, values are not negative.
// The scan for position i starts at the best cut found for position i - 1.
ll splitCost(const vector<ll>& a, int k) {
    int n = a.size();
    vector<ll> p(n + 1, 0);
    for (int i = 0; i < n; ++i) p[i + 1] = p[i] + a[i];
    vector<ll> prev(n + 1, LLONG_MAX), cur(n + 1);
    for (int i = 1; i <= n; ++i) prev[i] = p[i] * p[i];             // one block
    for (int t = 2; t <= k; ++t) {
        fill(cur.begin(), cur.end(), LLONG_MAX);
        int opt = t - 1;                                            // smallest possible last cut
        for (int i = t; i <= n; ++i)
            for (int j = opt; j < i; ++j) {
                ll value = prev[j] + (p[i] - p[j]) * (p[i] - p[j]);
                if (value < cur[i]) cur[i] = value, opt = j;
            }
        prev = cur;
    }
    return prev[n];
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    cout << splitCost(a, k) << "\n";
}
