#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// maximum matching between left 0..L-1 and right 0..R-1
struct HopcroftKarp {
    int L, R;
    vector<vector<int>> adj;
    vector<int> mateL, mateR, dist;
    HopcroftKarp(int l, int r) : L(l), R(r), adj(l), mateL(l, -1), mateR(r, -1), dist(l) {}
    void add(int u, int v) { adj[u].push_back(v); }
    bool layers() {                                       // BFS from all free left vertices at once
        queue<int> q;
        bool found = false;
        for (int u = 0; u < L; ++u) {
            dist[u] = mateL[u] < 0 ? 0 : -1;
            if (mateL[u] < 0) q.push(u);
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                int w = mateR[v];
                if (w < 0) found = true;
                else if (dist[w] < 0) dist[w] = dist[u] + 1, q.push(w);
            }
        }
        return found;
    }
    bool augment(int u) {
        for (int v : adj[u]) {
            int w = mateR[v];
            if (w < 0 || (dist[w] == dist[u] + 1 && augment(w))) {
                mateL[u] = v, mateR[v] = u;
                return true;
            }
        }
        dist[u] = -1;                                     // dead end: do not try again in this phase
        return false;
    }
    int solve() {
        int size = 0;
        while (layers())
            for (int u = 0; u < L; ++u)
                if (mateL[u] < 0 && augment(u)) ++size;
        return size;
    }
};
// a smallest set of vertices touching every edge, read off a maximum matching
pair<vector<int>, vector<int>> minimumVertexCover(HopcroftKarp& hk) {
    hk.solve();
    vector<bool> seenL(hk.L, false), seenR(hk.R, false);
    vector<int> stack;
    for (int u = 0; u < hk.L; ++u)
        if (hk.mateL[u] < 0) seenL[u] = true, stack.push_back(u);
    while (!stack.empty()) {                              // alternate: any edge rightwards, matched edge back
        int u = stack.back();
        stack.pop_back();
        for (int v : hk.adj[u]) {
            if (seenR[v]) continue;
            seenR[v] = true;
            int w = hk.mateR[v];
            if (w >= 0 && !seenL[w]) seenL[w] = true, stack.push_back(w);
        }
    }
    vector<int> left, right;
    for (int u = 0; u < hk.L; ++u)
        if (!seenL[u]) left.push_back(u);                 // unreached left vertices
    for (int v = 0; v < hk.R; ++v)
        if (seenR[v]) right.push_back(v);                 // reached right vertices
    return {left, right};
}
// [endregion]
int main() {
    int l, r, m;
    cin >> l >> r >> m;
    HopcroftKarp hk(l, r);
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v, hk.add(--u, --v);
    auto [left, right] = minimumVertexCover(hk);
    set<int> a(left.begin(), left.end()), b(right.begin(), right.end());
    bool covers = true;
    for (auto [u, v] : edges) covers = covers && (a.count(u) || b.count(v));
    cout << left.size() + right.size() << (covers ? " OK" : " MISSED") << "\n";
}
