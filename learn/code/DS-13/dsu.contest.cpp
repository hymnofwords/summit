#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// union by size without path compression, so that every union can be undone
struct RollbackDSU {
    vector<int> parent, size;
    vector<int> log;                                  // the root that was hung under another, or -1
    int components;
    explicit RollbackDSU(int n) : parent(n), size(n, 1), components(n) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) const {
        while (parent[x] != x) x = parent[x];
        return x;
    }
    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) { log.push_back(-1); return; }
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        --components;
        log.push_back(b);
    }
    void undo() {                                     // takes back the latest unite
        int b = log.back();
        log.pop_back();
        if (b < 0) return;
        size[parent[b]] -= size[b];
        parent[b] = b;
        ++components;
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    RollbackDSU d(n);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int a, b;
            cin >> a >> b;
            d.unite(a - 1, b - 1);
        } else if (type == 2) {
            if (!d.log.empty()) d.undo();
        } else cout << d.components << "\n";
    }
}
