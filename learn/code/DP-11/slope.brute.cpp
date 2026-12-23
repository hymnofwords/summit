#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& y : a) cin >> y;
    const int V = 41;
    vector<ll> dp(V, 0);
    for (ll x : a) {
        ll best = LLONG_MAX;
        for (int v = 0; v < V; ++v) {
            best = min(best, dp[v]);
            dp[v] = best + llabs(x - v);
        }
    }
    cout << *min_element(dp.begin(), dp.end()) << "\n";
}
