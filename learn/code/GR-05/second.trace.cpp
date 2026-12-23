#include <bits/stdc++.h>
using namespace std;
// Running example: 6 towns, 9 roads written as a b cost, numbered 1..9 in this order.
struct E { int a, b, w; };
const vector<E> G = {{1, 2, 3}, {1, 3, 3}, {2, 3, 2}, {2, 4, 7}, {3, 4, 5}, {3, 5, 6}, {4, 5, 4}, {4, 6, 9}, {5, 6, 4}};
const int N = 6;
struct D { vector<int> p; D(int n) : p(n + 1) { iota(p.begin(), p.end(), 0); } int f(int x) { return p[x] == x ? x : p[x] = f(p[x]); } bool u(int a, int b) { a = f(a); b = f(b); if (a == b) return false; p[a] = b; return true; } };
string groups(D& d) {
    map<int, vector<int>> m;
    for (int v = 1; v <= N; ++v) m[d.f(v)].push_back(v);
    vector<vector<int>> gs;
    for (auto& [k, g] : m) gs.push_back(g);
    sort(gs.begin(), gs.end());
    string s;
    for (auto& g : gs) {
        s += "{";
        for (size_t i = 0; i < g.size(); ++i) s += (i ? "," : "") + to_string(g[i]);
        s += "} ";
    }
    s.pop_back();
    return s;
}
string name(int i) { return to_string(G[i].a) + "-" + to_string(G[i].b); }
int main() {
    printf("Runner-up on the same roads. The cheapest tree uses 2-3, 1-2, 4-5, 5-6 and 3-4 (total 18). Add one road that is not in it, and drop the dearest road on the cycle that appears.\n\n");
    printf("| added road | cost | tree path between its ends | dearest road on that path | new total | note |\n|:---:|:---:|:---|:---:|:---:|:---|\n");
    vector<int> tree = {2, 0, 6, 8, 4};                     // indices of the tree roads
    vector<int> non = {1, 5, 3, 7};
    vector<vector<pair<int, int>>> adj(N + 1);
    for (int i : tree) { adj[G[i].a].push_back({G[i].b, i}); adj[G[i].b].push_back({G[i].a, i}); }
    int best = INT_MAX;
    for (int id : non) {
        vector<int> par(N + 1, -1), via(N + 1, -1);
        queue<int> q; q.push(G[id].a); par[G[id].a] = 0;
        while (!q.empty()) { int v = q.front(); q.pop(); for (auto [u, i] : adj[v]) if (par[u] < 0) { par[u] = v; via[u] = i; q.push(u); } }
        vector<int> path;
        for (int v = G[id].b; v != G[id].a; v = par[v]) path.push_back(via[v]);
        reverse(path.begin(), path.end());
        string ps; int mx = 0;
        for (int i : path) { ps += (ps.empty() ? "" : " + ") + name(i); mx = max(mx, G[i].w); }
        int total = 18 + G[id].w - mx;
        best = min(best, total);
        printf("| %s | %d | %s | %d | %d | %s |\n", name(id).c_str(), G[id].w, ps.c_str(), mx, total, total == 18 ? "same cost: a second cheapest network" : "");
    }
    printf("\nThe smallest new total is %d, so the runner-up (equal totals allowed) costs 18: swapping road 1-3 for road 1-2 gives a different network of the same cost. If the new total must be strictly larger, the road 1-3 ties with the dearest road 1-2 on its path, so the next smaller road 2-3 (cost 2) is dropped instead: 18 + 3 - 2 = 19. Road 3-5 gives 19 as well, so the strict answer is 19.\n", best);
}
