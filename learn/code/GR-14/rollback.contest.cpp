#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// edges appear and disappear; report the number of components after every step
struct Dsu {
    vector<int> parent, size, history;
    int parts;
    Dsu(int count) : parent(count), size(count, 1), parts(count) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) x = parent[x];       // no path compression: it would break undo
        return x;
    }
    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a, size[a] += size[b], --parts, history.push_back(b);
    }
    void undo(size_t to) {
        while (history.size() > to) {
            int b = history.back();
            history.pop_back();
            size[parent[b]] -= size[b], parent[b] = b, ++parts;
        }
    }
};
vector<int> components(int n, const vector<array<int, 2>>& toggles) {
    int q = toggles.size();
    vector<vector<pair<int, int>>> tree(4 * q);
    map<pair<int, int>, int> since;
    function<void(int, int, int, int, int, pair<int, int>)> add = [&](int node, int lo, int hi, int l, int r, pair<int, int> e) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { tree[node].push_back(e); return; }
        int mid = (lo + hi) / 2;
        add(2 * node, lo, mid, l, r, e), add(2 * node + 1, mid + 1, hi, l, r, e);
    };
    for (int i = 0; i < q; ++i) {
        pair<int, int> e = minmax(toggles[i][0], toggles[i][1]);
        auto it = since.find(e);
        if (it == since.end()) since[e] = i;                        // edge switched on
        else add(1, 0, q - 1, it->second, i - 1, e), since.erase(it);   // switched off
    }
    for (auto [e, start] : since) add(1, 0, q - 1, start, q - 1, e);
    Dsu d(n);
    vector<int> answer(q);
    function<void(int, int, int)> solve = [&](int node, int lo, int hi) {
        size_t mark = d.history.size();
        for (auto [a, b] : tree[node]) d.unite(a, b);
        if (lo == hi) answer[lo] = d.parts;
        else {
            int mid = (lo + hi) / 2;
            solve(2 * node, lo, mid), solve(2 * node + 1, mid + 1, hi);
        }
        d.undo(mark);
    };
    solve(1, 0, q - 1);
    return answer;
}
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<array<int, 2>> t(q);
    for (auto& x : t) cin >> x[0] >> x[1];
    for (int x : components(n, t)) cout << x << " ";
    cout << "\n";
}
