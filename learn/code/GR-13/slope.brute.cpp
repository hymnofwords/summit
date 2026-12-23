#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct E { int u, v, c, w; };
int n, m, s, t;
vector<E> es;
map<int, ll> best;                                 // flow value -> cheapest cost
void go(int i, vector<int>& bal, ll cost) {
    if (i == m) {
        for (int v = 0; v < n; ++v)
            if (v != s && v != t && bal[v]) return;
        int f = -bal[s];
        if (f >= 0 && (!best.count(f) || cost < best[f])) best[f] = cost;
        return;
    }
    for (int x = 0; x <= es[i].c; ++x) {
        bal[es[i].u] -= x, bal[es[i].v] += x;
        go(i + 1, bal, cost + (ll)x * es[i].w);
        bal[es[i].u] += x, bal[es[i].v] -= x;
    }
}
void readAll() {
    cin >> n >> m >> s >> t;
    es.resize(m);
    for (auto& e : es) cin >> e.u >> e.v >> e.c >> e.w;
    vector<int> bal(n, 0);
    go(0, bal, 0);
}
int main() {
    readAll();
    for (auto& [f, c] : best)
        if (f > 0) cout << f << " " << c << "\n";
    cout << "end\n";
}
