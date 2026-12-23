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
    printf("The Kruskal reconstruction tree of the same roads: towns are leaves 1 to 6, every merge makes a new node above the two groups it joins and carries the cost of the road.\n\n");
    printf("| new node | made by road | cost | children | towns below |\n|:---:|:---:|:---:|:---|:---:|\n");
    vector<int> ord(G.size());
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return G[x].w < G[y].w; });
    D d(N);
    vector<int> top(2 * N + 1), leaves(2 * N + 1, 0), up(2 * N + 1, 0), val(2 * N + 1, 0);
    iota(top.begin(), top.end(), 0);
    for (int v = 1; v <= N; ++v) leaves[v] = 1;
    int cnt = N;
    for (int i : ord) {
        int a = d.f(G[i].a), b = d.f(G[i].b);
        if (a == b) continue;
        int x = ++cnt, ta = top[a], tb = top[b];
        val[x] = G[i].w; leaves[x] = leaves[ta] + leaves[tb]; up[ta] = up[tb] = x;
        d.u(G[i].a, G[i].b); top[d.f(G[i].a)] = x;
        printf("| %d | %s | %d | %d and %d | %d |\n", x, name(i).c_str(), G[i].w, min(ta, tb), max(ta, tb), leaves[x]);
    }
    printf("\nParents: ");
    for (int v = 1; v < cnt; ++v) printf("%d->%d%s", v, up[v], v + 1 < cnt ? ", " : "");
    printf(". Values only grow on the way up: 2, 3, 4, 4, 5.\n\n");
    printf("| query | climb | answer |\n|:---|:---|:---|\n");
    for (auto [v, lim] : vector<pair<int, int>>{{1, 0}, {1, 3}, {4, 4}, {6, 4}, {6, 5}}) {
        string climb = to_string(v);
        int x = v;
        while (up[x] && val[up[x]] <= lim) { x = up[x]; climb += " -> " + to_string(x); }
        printf("| from town %d with limit %d | %s | %d towns |\n", v, lim, climb.c_str(), leaves[x]);
    }
    printf("\nThe climb stops at the first parent whose cost is above the limit. For two towns a and b the minimax cost is the value at the lowest common ancestor: towns 1 and 6 have it at node 11 with value 5; towns 4 and 6 at node 10 with value 4.\n");
}
