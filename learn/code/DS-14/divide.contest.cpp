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
// for every edge i, the number of groups when edge i is left out and all others are present
vector<int> groupsWithout(int n, const vector<pair<int, int>>& e) {
    DSU d(n);
    vector<int> answer(e.size());
    auto solve = [&](auto&& self, int l, int r) -> void {        // edges outside [l, r] are already united
        if (l == r) {
            answer[l] = d.groups;
            return;
        }
        int m = (l + r) / 2;
        size_t mark = d.log.size();
        for (int i = m + 1; i <= r; ++i) d.unite(e[i].first, e[i].second);
        self(self, l, m);
        d.undo(mark);
        for (int i = l; i <= m; ++i) d.unite(e[i].first, e[i].second);
        self(self, m + 1, r);
        d.undo(mark);
    };
    if (!e.empty()) solve(solve, 0, (int)e.size() - 1);
    return answer;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    for (int g : groupsWithout(n, e)) cout << g << " ";
    cout << "\n";
}
