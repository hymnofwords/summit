#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Line {
    ll m, b;
    ll at(ll x) const { return m * x + b; }
};
const Line NONE{0, LLONG_MAX};
// minimum over lines at integer points lo..hi, any order of insertion and query
struct LiChao {
    ll lo, hi;
    vector<Line> t;
    LiChao(ll l, ll h) : lo(l), hi(h), t(4 * (h - l + 1), NONE) {}
    static ll value(const Line& f, ll x) { return f.b == LLONG_MAX ? LLONG_MAX : f.at(x); }
    void add(Line f) { add(1, lo, hi, f); }
    void add(int node, ll l, ll r, Line f) {
        ll mid = l + (r - l) / 2;
        if (value(f, mid) < value(t[node], mid)) swap(f, t[node]);    // keep the winner at the middle
        if (l == r) return;
        if (value(f, l) < value(t[node], l)) add(2 * node, l, mid, f);
        else if (value(f, r) < value(t[node], r)) add(2 * node + 1, mid + 1, r, f);
    }
    ll query(ll x) const {
        ll best = LLONG_MAX, l = lo, r = hi;
        for (int node = 1;;) {
            best = min(best, value(t[node], x));
            if (l == r) return best;
            ll mid = l + (r - l) / 2;
            if (x <= mid) node = 2 * node, r = mid;
            else node = 2 * node + 1, l = mid + 1;
        }
    }
};
// a Li Chao tree that can undo its most recent changes
struct Rollback : LiChao {
    vector<pair<int, Line>> log;
    using LiChao::LiChao;
    void push(int node, ll l, ll r, Line f) {
        ll mid = l + (r - l) / 2;
        if (value(f, mid) < value(t[node], mid)) {
            log.push_back({node, t[node]});
            swap(f, t[node]);
        }
        if (l == r) return;
        if (value(f, l) < value(t[node], l)) push(2 * node, l, mid, f);
        else if (value(f, r) < value(t[node], r)) push(2 * node + 1, mid + 1, r, f);
    }
    void undo(size_t mark) {
        while (log.size() > mark) {
            t[log.back().first] = log.back().second;
            log.pop_back();
        }
    }
};
// each vertex adds a line; answer[v] is the minimum at x[v] over the lines on the path from the root
vector<ll> pathMinimum(const vector<int>& parent, const vector<Line>& line, const vector<ll>& x) {
    int n = parent.size();
    vector<vector<int>> child(n);
    for (int v = 1; v < n; ++v) child[parent[v]].push_back(v);
    Rollback tree(-100, 100);
    vector<ll> answer(n);
    vector<pair<int, size_t>> stack{{0, 0}};                  // vertex, log mark; a negative vertex means leave
    while (!stack.empty()) {
        auto [v, mark] = stack.back();
        stack.pop_back();
        if (v < 0) {
            tree.undo(mark);
            continue;
        }
        stack.push_back({-1, tree.log.size()});
        tree.push(1, tree.lo, tree.hi, line[v]);
        answer[v] = tree.query(x[v]);
        for (int u : child[v]) stack.push_back({u, 0});
    }
    return answer;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> parent(n, 0);
    for (int v = 1; v < n; ++v) cin >> parent[v], --parent[v];
    vector<Line> line(n);
    vector<ll> x(n);
    for (int v = 0; v < n; ++v) cin >> line[v].m >> line[v].b >> x[v];
    for (ll a : pathMinimum(parent, line, x)) cout << a << " ";
    cout << "\n";
}
