#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, a, b, k;
    cin >> n >> m >> a >> b >> k;
    vector<pair<int, int>> e(m);
    for (auto& [u, v] : e) cin >> u >> v;
    vector<long long> at(n + 1, 0);
    at[a] = 1;
    while (k--) {
        vector<long long> next(n + 1, 0);
        for (auto [u, v] : e) next[v] = (next[v] + at[u]) % 1000000007;
        at = next;
    }
    cout << at[b] << "\n";
}
