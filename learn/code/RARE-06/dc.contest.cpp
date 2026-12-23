#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// same task by divide and conquer on the best index: O((n + m) log(n + m))
vector<ll> byDivideAndConquer(const vector<ll>& a, const vector<ll>& b) {
    int n = a.size(), m = b.size();
    vector<ll> c(n + m - 1);
    function<void(int, int, int, int)> solve = [&](int lo, int hi, int from, int to) {
        if (lo > hi) return;
        int k = (lo + hi) / 2, best = -1;
        for (int i = max(from, k - m + 1); i <= min({to, k, n - 1}); ++i)
            if (best < 0 || a[i] + b[k - i] < a[best] + b[k - best]) best = i;
        c[k] = a[best] + b[k - best];
        solve(lo, k - 1, from, best);                           // smaller k never needs a larger i
        solve(k + 1, hi, best, to);
    };
    solve(0, n + m - 2, 0, n - 1);
    return c;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    for (ll x : byDivideAndConquer(a, b)) cout << x << " ";
    cout << "\n";
}
