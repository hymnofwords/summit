#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct DSU {                                             // union by size, no path compression: undoable
    vector<int> p, sz, log;
    int groups;
    explicit DSU(int n) : p(n), sz(n, 1), groups(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) const { while (p[x] != x) x = p[x]; return x; }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a, sz[a] += sz[b], --groups;
        log.push_back(b);
        return true;
    }
    void undo(size_t mark) {
        while (log.size() > mark) {
            int b = log.back();
            log.pop_back();
            sz[p[b]] -= sz[b], p[b] = b, ++groups;
        }
    }
};
// edges are added one per step; for each pair, the first step after which they are connected, or -1
vector<int> firstConnected(int n, const vector<pair<int, int>>& e, const vector<pair<int, int>>& q) {
    int m = e.size(), k = q.size();
    vector<int> lo(k, 0), hi(k, m + 1);                          // answer in [lo, hi]; m + 1 means never
    for (bool again = true; again;) {
        again = false;
        vector<vector<int>> at(m + 1);
        for (int i = 0; i < k; ++i)
            if (lo[i] < hi[i]) at[(lo[i] + hi[i]) / 2].push_back(i), again = true;
        DSU d(n);
        for (int step = 0; step <= m; ++step) {
            if (step > 0) d.unite(e[step - 1].first, e[step - 1].second);
            for (int i : at[step]) {                             // every query with this midpoint, in one sweep
                if (d.find(q[i].first) == d.find(q[i].second)) hi[i] = step;
                else lo[i] = step + 1;
            }
        }
    }
    for (int& x : lo)
        if (x > m) x = -1;
    return lo;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m), q(k);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    for (auto& [a, b] : q) cin >> a >> b, --a, --b;
    for (int x : firstConnected(n, e, q)) cout << x << "\n";
}
