#include <bits/stdc++.h>
using namespace std;
// [region snippet]
using Mask = unsigned long long;
// size of the largest independent set among the vertices of `live`; near[v] = neighbours of v
int independent(const vector<Mask>& near, Mask live) {
    int pick = -1, most = 0;
    for (Mask rest = live; rest; rest &= rest - 1) {
        int v = __builtin_ctzll(rest);
        int d = __builtin_popcountll(near[v] & live);
        if (d > most) most = d, pick = v;
    }
    if (pick < 0) return __builtin_popcountll(live);          // no edges left: take all
    Mask without = live & ~(Mask(1) << pick);
    int skip = independent(near, without);                     // pick is left out
    int take = 1 + independent(near, without & ~near[pick]);   // pick is taken
    return max(skip, take);
}
// a clique in G is an independent set in the complement of G
int largestClique(int n, const vector<pair<int, int>>& edges) {
    Mask all = (Mask(1) << n) - 1;
    vector<Mask> other(n);
    for (int v = 0; v < n; ++v) other[v] = all & ~(Mask(1) << v);
    for (auto [a, b] : edges) other[a] &= ~(Mask(1) << b), other[b] &= ~(Mask(1) << a);
    return independent(other, all);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    cout << largestClique(n, e) << "\n";
}
