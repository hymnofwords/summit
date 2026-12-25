#include <bits/stdc++.h>
using namespace std;

// Static top tree. Query: the largest sum of a path that starts at the root and goes down.
// A cluster stores sum (the whole spine) and best (the best path from its top).
struct StaticTopTree {
    struct Node { int l = -1, r = -1, p = -1, v = -1; char type; long long sum = 0, best = 0; };
    vector<Node> t;
    vector<vector<int>> g;
    vector<long long> w;
    vector<int> sz, heavy, own;        // own[v] = the node that holds vertex v
    int root;

    StaticTopTree(vector<vector<int>> children, vector<long long> weight)
        : g(move(children)), w(move(weight)), sz(g.size()), heavy(g.size(), -1), own(g.size()) {
        measure(0);
        root = path(0);
    }
    void measure(int v) {
        sz[v] = 1;
        for (int c : g[v]) {
            measure(c);
            sz[v] += sz[c];
            if (heavy[v] < 0 || sz[c] > sz[heavy[v]]) heavy[v] = c;
        }
    }
    int add(char type, int l, int r, int v) {
        int id = t.size();
        t.push_back({l, r, -1, v, type});
        if (l >= 0) t[l].p = id;
        if (r >= 0) t[r].p = id;
        if (type == 'V') own[v] = id;
        pull(id);
        return id;
    }
    void pull(int i) {
        Node& x = t[i];
        if (x.type == 'V') {           // one spine vertex with its raked light children
            long long down = x.l < 0 ? 0 : t[x.l].best;
            x.sum = w[x.v];
            x.best = w[x.v] + max(0LL, down);
        } else if (x.type == 'R') {    // rake: two hanging subtrees side by side
            x.best = max(t[x.l].best, t[x.r].best);
        } else {                       // compress: upper part, then lower part
            x.sum = t[x.l].sum + t[x.r].sum;
            x.best = max(t[x.l].best, t[x.l].sum + t[x.r].best);
        }
    }
    // Join items into a tree balanced by vertex count.
    int join(const vector<pair<int, int>>& a, int lo, int hi, char type) {
        if (hi - lo == 1) return a[lo].first;
        int total = 0, seen = 0, mid = lo;
        for (int i = lo; i < hi; i++) total += a[i].second;
        while (mid < hi - 1 && 2 * (seen + a[mid].second) <= total) seen += a[mid++].second;
        if (mid == lo) mid++;
        int l = join(a, lo, mid, type), r = join(a, mid, hi, type);
        return add(type, l, r, -1);
    }
    int path(int top) {                // the cluster for the whole subtree of top
        vector<pair<int, int>> spine;
        for (int v = top; v >= 0; v = heavy[v]) {
            vector<pair<int, int>> light;
            for (int c : g[v])
                if (c != heavy[v]) light.push_back({path(c), sz[c]});
            int rake = light.empty() ? -1 : join(light, 0, light.size(), 'R');
            spine.push_back({add('V', rake, -1, v), sz[v] - (heavy[v] < 0 ? 0 : sz[heavy[v]])});
        }
        return join(spine, 0, spine.size(), 'C');
    }
    void update(int v, long long value) {
        w[v] = value;
        for (int i = own[v]; i >= 0; i = t[i].p) pull(i);
    }
    long long query() const { return t[root].best; }
};

int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<int>> children(n);
    for (int v = 1; v < n; v++) { int p; cin >> p; children[p].push_back(v); }   // p < v
    vector<long long> w(n);
    for (auto& x : w) cin >> x;
    StaticTopTree st(children, w);
    cout << st.query() << '\n';
    while (q--) {
        int v; long long x;
        cin >> v >> x;
        st.update(v, x);
        cout << st.query() << '\n';
    }
}
