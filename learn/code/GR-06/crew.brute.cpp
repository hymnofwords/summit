// Brute force: level[v] = 1 + the largest level among its requirements, found by relaxing every requirement n times.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    vector<int> level(n + 1, 1);
    for (int round = 0; round < n; ++round)
        for (auto [a, b] : e) level[b] = max(level[b], level[a] + 1);
    vector<int> cnt(n + 2, 0);
    for (int v = 1; v <= n; ++v) ++cnt[level[v]];
    cout << *max_element(cnt.begin(), cnt.end()) << "\n";
}
