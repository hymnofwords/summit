#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Edge { int from, to; ll cost; };
struct Dsu {                                           // union by size with undo
    vector<int> e;
    vector<pair<int, int>> history;
    Dsu(int n) : e(n, -1) {}
    int find(int x) const { return e[x] < 0 ? x : find(e[x]); }
    bool join(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (e[a] > e[b]) swap(a, b);
        history.push_back({a, e[a]}), history.push_back({b, e[b]});
        e[a] += e[b], e[b] = a;
        return true;
    }
    void rollback(int size) {
        while ((int)history.size() > size) e[history.back().first] = history.back().second, history.pop_back();
    }
};
struct Node {                                          // skew heap with a lazy subtraction
    Edge key;
    Node *l = nullptr, *r = nullptr;
    ll delta = 0;
    void push() {
        key.cost += delta;
        if (l) l->delta += delta;
        if (r) r->delta += delta;
        delta = 0;
    }
};
Node* meld(Node* a, Node* b) {
    if (!a || !b) return a ? a : b;
    a->push(), b->push();
    if (a->key.cost > b->key.cost) swap(a, b);
    a->r = meld(b, a->r);
    swap(a->l, a->r);
    return a;
}
// {cost, parent of every vertex}; cost -1 if some vertex is unreachable; O(m log n)
pair<ll, vector<int>> fastArborescence(int n, int root, const vector<Edge>& edges) {
    Dsu dsu(n);
    vector<Node> pool;
    pool.reserve(edges.size());
    vector<Node*> heap(n, nullptr);
    for (const Edge& e : edges) pool.push_back({e}), heap[e.to] = meld(heap[e.to], &pool.back());
    ll total = 0;
    vector<int> seen(n, -1), path(n), parent(n, -1);
    seen[root] = root;
    vector<Edge> taken(n), in(n, {-1, -1, 0});
    deque<tuple<int, int, vector<Edge>>> cycles;       // representative, time, edges of the cycle
    for (int s = 0; s < n; ++s) {
        int u = dsu.find(s), length = 0;
        while (seen[u] < 0) {
            while (heap[u]) {                          // discard edges that stay inside the component
                heap[u]->push();
                if (dsu.find(heap[u]->key.from) != u) break;
                heap[u] = meld(heap[u]->l, heap[u]->r);
            }
            if (!heap[u]) return {-1, {}};
            Edge e = heap[u]->key;
            heap[u]->delta -= e.cost;                  // reduce every other edge entering u
            heap[u]->push();
            heap[u] = meld(heap[u]->l, heap[u]->r);
            taken[length] = e, path[length++] = u, seen[u] = s;
            total += e.cost;
            u = dsu.find(e.from);
            if (seen[u] == s) {                        // contract the cycle just closed
                Node* merged = nullptr;
                int end = length, time = dsu.history.size(), w;
                do merged = meld(merged, heap[w = path[--length]]);
                while (dsu.join(u, w));
                u = dsu.find(u), heap[u] = merged, seen[u] = -1;
                cycles.push_front({u, time, {taken.begin() + length, taken.begin() + end}});
            }
        }
        for (int i = 0; i < length; ++i) in[dsu.find(taken[i].to)] = taken[i];
    }
    for (auto& [u, time, inside] : cycles) {           // expand, newest first
        dsu.rollback(time);
        Edge entry = in[u];
        for (auto& e : inside) in[dsu.find(e.to)] = e;
        in[dsu.find(entry.to)] = entry;
    }
    for (int v = 0; v < n; ++v) parent[v] = v == root ? -1 : in[v].from;
    return {total, parent};
}
// [endregion]
// true if parent[] is a tree from root whose cheapest matching edges add up to total
bool valid(int n, int root, const vector<Edge>& edges, const vector<int>& parent, ll total) {
    ll sum = 0;
    for (int v = 0; v < n; ++v) {
        int u = v;
        for (int step = 0; step < n && u != root; ++step) u = parent[u];
        if (u != root) return false;
        if (v == root) continue;
        ll cheapest = LLONG_MAX;
        for (auto& e : edges)
            if (e.from == parent[v] && e.to == v) cheapest = min(cheapest, e.cost);
        if (cheapest == LLONG_MAX) return false;
        sum += cheapest;
    }
    return sum == total;
}
int main() {
    int n, m, root;
    cin >> n >> m >> root;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.from >> e.to >> e.cost;
    auto [total, parent] = fastArborescence(n, root, edges);
    if (total < 0) { cout << -1 << "\n"; return 0; }
    cout << total << " " << (valid(n, root, edges, parent, total) ? "OK" : "BAD") << "\n";
}
