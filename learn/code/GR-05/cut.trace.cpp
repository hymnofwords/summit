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
    printf("The cycle rule at work: examine the roads from the dearest to the cheapest and close a road when the others still connect every town (equal costs: the later road first).\n\n");
    printf("| step | road | cost | a cycle through it, all of whose other roads are no dearer | verdict |\n|:---:|:---:|:---:|:---|:---|\n");
    vector<int> ord(G.size());
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return G[x].w != G[y].w ? G[x].w > G[y].w : x > y; });
    vector<bool> open(G.size(), true);
    int step = 0, saved = 0;
    for (int id : ord) {
        open[id] = false;
        // find a path between the ends over open roads (BFS keeps parents)
        vector<int> par(N + 1, -1), via(N + 1, -1);
        queue<int> q; q.push(G[id].a); par[G[id].a] = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int i = 0; i < (int)G.size(); ++i) {
                if (!open[i]) continue;
                int u = G[i].a == v ? G[i].b : G[i].b == v ? G[i].a : -1;
                if (u > 0 && par[u] < 0) { par[u] = v; via[u] = i; q.push(u); }
            }
        }
        string cyc, verdict;
        if (par[G[id].b] >= 0) {
            vector<int> path;
            for (int v = G[id].b; v != G[id].a; v = par[v]) path.push_back(via[v]);
            reverse(path.begin(), path.end());
            cyc = name(id);
            for (int i : path) cyc += " + " + name(i);
            verdict = "close (it is a heaviest road of that cycle)";
            saved += G[id].w;
        } else { open[id] = true; cyc = "none: it is the only way across some cut"; verdict = "keep"; }
        printf("| %d | %s | %d | %s | %s |\n", ++step, name(id).c_str(), G[id].w, cyc.c_str(), verdict.c_str());
    }
    printf("\nFour roads were closed, saving %d, and five roads remain: 1-2, 2-3, 3-4, 4-5, 5-6 (roads 1-2 and 1-3 cost the same; 1-3 was examined first and closed, so 1-2 stayed). Road 3-4 was kept because every road across the cut between towns {1,2,3} and {4,5,6} was gone except it.\n", saved);
}
