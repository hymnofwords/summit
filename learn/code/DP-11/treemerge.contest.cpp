#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// heaviest connected set of exactly k vertices that contains the root 0
vector<ll> solve(int u, const vector<ll>& w, const vector<vector<int>>& child) {
    vector<ll> best{LLONG_MIN / 4, w[u]};                 // best[s] = heaviest set of size s containing u
    for (int c : child[u]) {
        vector<ll> sub = solve(c, w, child);
        vector<ll> merged(best.size() + sub.size() - 1, LLONG_MIN / 4);
        for (int i = 1; i < (int)best.size(); ++i) {
            merged[i] = max(merged[i], best[i]);          // take nothing from this child
            for (int j = 1; j < (int)sub.size(); ++j) merged[i + j] = max(merged[i + j], best[i] + sub[j]);
        }
        best = merged;
    }
    return best;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> w(n);
    for (ll& y : w) cin >> y;
    vector<vector<int>> child(n);
    for (int i = 1; i < n; ++i) {
        int p;
        cin >> p;                                         // parent of vertex i is smaller than i
        child[p].push_back(i);
    }
    cout << solve(0, w, child)[k] << "\n";
}
