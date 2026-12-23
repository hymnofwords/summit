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
// ops: 1 a b adds an edge, 2 a b removes it, 3 0 0 asks the number of groups
vector<int> offlineGroups(int n, const vector<array<int, 3>>& ops) {
    int q = ops.size();
    vector<vector<pair<int, int>>> node(4 * q);
    auto add = [&](auto&& self, int v, int l, int r, int a, int b, pair<int, int> e) -> void {
        if (b < l || r < a) return;
        if (a <= l && r <= b) { node[v].push_back(e); return; }
        int m = (l + r) / 2;
        self(self, 2 * v, l, m, a, b, e);
        self(self, 2 * v + 1, m + 1, r, a, b, e);
    };
    map<pair<int, int>, vector<int>> open;                      // copies of an edge may be added twice
    for (int i = 0; i < q; ++i) {
        auto [type, a, b] = ops[i];
        pair<int, int> e = minmax(a, b);
        if (type == 1) open[e].push_back(i);
        else if (type == 2 && !open[e].empty()) {
            add(add, 1, 0, q - 1, open[e].back(), i - 1, e);
            open[e].pop_back();
        }
    }
    for (auto& [e, starts] : open)
        for (int from : starts) add(add, 1, 0, q - 1, from, q - 1, e);
    DSU d(n);
    vector<int> answer;
    auto walk = [&](auto&& self, int v, int l, int r) -> void {
        size_t mark = d.log.size();
        for (auto [a, b] : node[v]) d.unite(a, b);
        if (l == r) {
            if (ops[l][0] == 3) answer.push_back(d.groups);
        } else {
            int m = (l + r) / 2;
            self(self, 2 * v, l, m);
            self(self, 2 * v + 1, m + 1, r);
        }
        d.undo(mark);
    };
    walk(walk, 1, 0, q - 1);
    return answer;
}
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<array<int, 3>> ops(q);
    for (auto& [t, a, b] : ops) {
        cin >> t;
        if (t != 3) cin >> a >> b, --a, --b;
    }
    for (int g : offlineGroups(n, ops)) cout << g << "\n";
}
