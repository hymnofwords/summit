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
// groups after adding edges l..r (0-based, inclusive) to n isolated vertices, for every query, one DSU reused
vector<int> groupsForRanges(int n, const vector<pair<int, int>>& e, const vector<pair<int, int>>& q) {
    DSU d(n);
    vector<int> answer;
    for (auto [l, r] : q) {
        for (int i = l; i <= r; ++i) d.unite(e[i].first, e[i].second);
        answer.push_back(d.groups);
        d.undo(0);                                              // back to the empty graph without rebuilding
    }
    return answer;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m), q(k);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    for (auto& [l, r] : q) cin >> l >> r, --l, --r;
    for (int g : groupsForRanges(n, e, q)) cout << g << "\n";
}
