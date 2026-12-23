#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region card]
// a card for a stretch of one heavy path: best[a][b] = best total when the top vertex
// is taken only if a = 1 allows it, and the bottom vertex only if b = 1 allows it
struct Card {
    ll best[2][2];
};
Card join(const Card& up, const Card& down) {
    Card c;
    for (int a = 0; a < 2; ++a)
        for (int b = 0; b < 2; ++b)                   // of two touching vertices, at most one is allowed
            c.best[a][b] = max(up.best[a][0] + down.best[1][b], up.best[a][1] + down.best[0][b]);
    return c;
}
// one vertex: skip = best of the light children in any state, take = own weight + light children skipped
Card single(ll skip, ll take) { return {{{skip, skip}, {skip, max(skip, take)}}}; }
// [endregion]
struct Moving {
    int n, size = 1, timer = 0;
    vector<vector<int>> adj;
    vector<int> parent, heavy, top, pos, last;
    vector<ll> weight, skip, take;                    // light children only
    vector<Card> tree;
    Moving(vector<vector<int>> g, vector<ll> w)
        : n((int)g.size()), adj(std::move(g)), parent(n, -1), heavy(n, -1), top(n), pos(n), last(n),
          weight(std::move(w)), skip(n, 0), take(n, 0) {
        vector<int> order{0}, sub(n, 1);
        for (int i = 0; i < (int)order.size(); ++i)
            for (int c : adj[order[i]]) if (c != parent[order[i]]) parent[c] = order[i], order.push_back(c);
        for (int i = n - 1; i > 0; --i) sub[parent[order[i]]] += sub[order[i]];
        for (int i = n - 1; i > 0; --i) {
            int v = order[i], p = parent[v];
            if (heavy[p] < 0 || sub[v] > sub[heavy[p]]) heavy[p] = v;
        }
        for (int v : order)
            if (v == 0 || heavy[parent[v]] != v) {
                int end = v;
                for (int u = v; u >= 0; u = heavy[u]) top[u] = v, pos[u] = timer++, end = u;
                last[v] = pos[end];
            }
        while (size < n) size *= 2;
        tree.assign(2 * size, Card{{{0, 0}, {0, 0}}});
        for (int i = n - 1; i >= 0; --i) {            // children come before parents
            int v = order[i];
            tree[size + pos[v]] = single(skip[v], take[v] + weight[v]);
            if (top[v] == v && parent[v] >= 0) {
                Card c = slow(pos[v], last[v]);
                skip[parent[v]] += c.best[1][1], take[parent[v]] += c.best[0][1];
            }
        }
        for (int i = size - 1; i > 0; --i) tree[i] = join(tree[2 * i], tree[2 * i + 1]);
    }
    Card slow(int l, int r) const {                   // only while building: total length n
        Card c = tree[size + l];
        for (int i = l + 1; i <= r; ++i) c = join(c, tree[size + i]);
        return c;
    }
    // [region climb]
    Card query(int l, int r) const {                  // the stretch l..r, in order
        bool hasL = false, hasR = false;
        Card L{}, R{};
        for (l += size, r += size + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) L = hasL ? join(L, tree[l]) : tree[l], hasL = true, ++l;
            if (r & 1) --r, R = hasR ? join(tree[r], R) : tree[r], hasR = true;
        }
        return hasL && hasR ? join(L, R) : hasL ? L : R;
    }
    ll change(int v, ll w) {
        weight[v] = w;
        while (true) {
            int t = top[v], p = parent[t];
            Card old = query(pos[t], last[t]);
            tree[size + pos[v]] = single(skip[v], take[v] + weight[v]);
            for (int i = (size + pos[v]) / 2; i > 0; i /= 2) tree[i] = join(tree[2 * i], tree[2 * i + 1]);
            Card now = query(pos[t], last[t]);
            if (p < 0) return now.best[1][1];         // the root's path holds the answer
            skip[p] += now.best[1][1] - old.best[1][1];   // swap the old report for the new one
            take[p] += now.best[0][1] - old.best[0][1];
            v = p;
        }
    }
    // [endregion]
};
// [region lamps]
// the farthest two lit vertices, under switching: a segment tree of diameters over the vertex numbers
struct Lamps {
    int size = 1;
    function<int(int, int)> dist;
    vector<array<int, 3>> best;                       // (a, b, distance); a = -1 means nothing is lit
    Lamps(int n, function<int(int, int)> d) : dist(std::move(d)) {
        while (size < n) size *= 2;
        best.assign(2 * size, {-1, -1, -1});
    }
    array<int, 3> merge(const array<int, 3>& x, const array<int, 3>& y) const {
        if (x[0] < 0) return y;
        if (y[0] < 0) return x;
        array<int, 3> r = x[2] >= y[2] ? x : y;
        for (int a : {x[0], x[1]})
            for (int b : {y[0], y[1]})
                if (int d = dist(a, b); d > r[2]) r = {a, b, d};
        return r;
    }
    int toggle(int v) {
        int i = size + v;
        best[i] = best[i][0] < 0 ? array<int, 3>{v, v, 0} : array<int, 3>{-1, -1, -1};
        while (i /= 2) best[i] = merge(best[2 * i], best[2 * i + 1]);
        return best[1][2];
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> w(n);
    for (ll& x : w) cin >> x;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    Moving m(g, w);
    vector<int> depth(n, 0);
    {
        vector<int> st{0};
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (int c : g[v]) if (c != m.parent[v]) depth[c] = depth[v] + 1, st.push_back(c);
        }
    }
    Lamps lamps(n, [&](int a, int b) {                // distance through the heavy paths
        int d = depth[a] + depth[b];
        while (m.top[a] != m.top[b]) {
            if (depth[m.top[a]] < depth[m.top[b]]) swap(a, b);
            a = m.parent[m.top[a]];
        }
        return d - 2 * min(depth[a], depth[b]);
    });
    while (q--) {
        int type, v;
        cin >> type >> v;
        if (type == 1) {
            ll x;
            cin >> x;
            cout << m.change(v, x) << "\n";
        } else cout << lamps.toggle(v) << "\n";
    }
}
