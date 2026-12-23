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
// all edges exist at first; they are removed in the given order; report the groups after each removal
vector<int> groupsAfterRemovals(int n, const vector<pair<int, int>>& e, const vector<int>& order) {
    int m = e.size();
    vector<char> removed(m, 0);
    for (int i : order) removed[i] = 1;
    DSU d(n);
    for (int i = 0; i < m; ++i)
        if (!removed[i]) d.unite(e[i].first, e[i].second);       // the graph at the very end
    vector<int> answer(order.size());
    for (int k = (int)order.size() - 1; k >= 0; --k) {           // walk back in time: removals become additions
        answer[k] = d.groups;
        d.unite(e[order[k]].first, e[order[k]].second);
    }
    return answer;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    vector<int> order(k);
    for (int& x : order) cin >> x, --x;
    for (int g : groupsAfterRemovals(n, e, order)) cout << g << "\n";
}
