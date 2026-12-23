#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// each constraint (a, b, c) means x[b] - x[a] <= c; returns the largest solution with all x <= 0
vector<ll> solveDifferences(int n, const vector<array<ll, 3>>& rules) {
    vector<ll> x(n, 0);                                         // as if an extra node had a 0-edge to everyone
    for (int round = 0; round <= n; ++round) {
        bool changed = false;
        for (auto [a, b, c] : rules)
            if (x[a] + c < x[b]) x[b] = x[a] + c, changed = true;
        if (!changed) return x;
    }
    return {};                                                  // still improving: a negative cycle
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 3>> rules(m);
    for (auto& [a, b, c] : rules) cin >> a >> b >> c;
    auto x = solveDifferences(n, rules);
    if (x.empty()) cout << "NO\n";
    else {
        cout << "YES\n";
        for (ll v : x) cout << v << " ";
        cout << "\n";
    }
}
