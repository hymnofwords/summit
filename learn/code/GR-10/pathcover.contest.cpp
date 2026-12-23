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
// fewest vertex-disjoint paths that cover every vertex of a DAG: every matched edge glues two paths into one
int minimumPathCover(int n, const vector<pair<int, int>>& edges) {
    HopcroftKarp hk(n, n);                                // left copy = "has a successor", right = "has a predecessor"
    for (auto [u, v] : edges) hk.add(u, v);
    return n - hk.solve();
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v, --u, --v;
    cout << minimumPathCover(n, edges) << "\n";
}
