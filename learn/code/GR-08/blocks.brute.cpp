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
    int m = M;
    vector<vector<int>> C;
    for (int x = 1; x <= N; ++x) C.push_back(comps(x, -1));
    vector<int> b(m);
    for (int i = 0; i < m; ++i) {
        b[i] = i;
        for (int j = 0; j < i; ++j) {
            bool same = true;                        // no single vertex separates the two edges
            for (int x = 1; x <= N; ++x) {
                int a = E[i].first == x ? E[i].second : E[i].first;
                int c = E[j].first == x ? E[j].second : E[j].first;
                if (C[x - 1][a] != C[x - 1][c]) same = false;
            }
            if (same) { b[i] = b[j]; break; }
        }
    }
    map<int, int> first;
    for (int i = 0; i < m; ++i) {
        if (!first.count(b[i])) first[b[i]] = i + 1;
        cout << first[b[i]] << " ";
    }
    cout << "\n";
}
