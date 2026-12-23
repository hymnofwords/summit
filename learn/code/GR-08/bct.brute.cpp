#include <bits/stdc++.h>
using namespace std;
vector<pair<int, int>> E;
int N, M;
// component label of every vertex, ignoring one vertex and one edge
vector<int> comps(int noVertex, int noEdge) {
    vector<int> p(N + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (int i = 0; i < M; ++i) {
        auto [a, b] = E[i];
        if (i == noEdge || a == noVertex || b == noVertex) continue;
        p[find(a)] = find(b);
    }
    vector<int> r(N + 1);
    for (int v = 1; v <= N; ++v) r[v] = v == noVertex ? -1 : find(v);
    return r;
}
int count(int noVertex, int noEdge) {
    auto c = comps(noVertex, noEdge);
    set<int> s;
    for (int v = 1; v <= N; ++v) if (v != noVertex) s.insert(c[v]);
    return s.size();
}
void read() { cin >> N >> M; E.resize(M); for (auto& [a, b] : E) cin >> a >> b; }
int main() {
    read();
    int q;
    cin >> q;
    while (q--) {
        int a, b, k = 0;
        cin >> a >> b;
        for (int x = 1; x <= N; ++x) {
            if (x == a || x == b || a == b) continue;
            auto c = comps(x, -1);
            k += c[a] != c[b];
        }
        cout << k << "\n";
    }
}
