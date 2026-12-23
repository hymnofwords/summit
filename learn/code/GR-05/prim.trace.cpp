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
    printf("The same roads, Prim started at town 1. Each heap entry is written cost:town (the cost of the link and the town it would bring in).\n\n");
    printf("| step | taken from the heap | what happens | heap afterwards (smallest first) |\n|:---:|:---:|:---|:---|\n");
    vector<vector<pair<int, int>>> adj(N + 1);
    for (auto& e : G) { adj[e.a].push_back({e.b, e.w}); adj[e.b].push_back({e.a, e.w}); }
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    vector<bool> in(N + 1, false);
    pq.push({0, 1});
    int step = 0, total = 0;
    while (!pq.empty()) {
        auto [c, v] = pq.top(); pq.pop();
        string what;
        if (in[v]) what = "stale: town " + to_string(v) + " is already in, skip";
        else {
            in[v] = true; total += c;
            what = "town " + to_string(v) + " joins" + (c ? " at cost " + to_string(c) : " (the start)");
            string add;
            for (auto [u, w] : adj[v]) if (!in[u]) { pq.push({w, u}); add += (add.empty() ? "" : ", ") + to_string(w) + ":" + to_string(u); }
            if (!add.empty()) what += "; pushes " + add;
        }
        auto copy = pq; string rest;
        while (!copy.empty()) { rest += (rest.empty() ? "" : " ") + to_string(copy.top().first) + ":" + to_string(copy.top().second); copy.pop(); }
        printf("| %d | %d:%d | %s | %s |\n", ++step, c, v, what.c_str(), rest.empty() ? "empty" : rest.c_str());
    }
    printf("\nTotal cost %d, the same as Kruskal. The towns joined in the order 1, 2, 3, 4, 5, 6. Entries such as 3:3 were pushed when town 1 joined, then outdated by the cheaper link 2:3 that came from town 2; they were skipped when they came out.\n", total);
}
