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
    printf("Minimax paths on the same roads. Kruskal merges two groups; every pair with one town in each group gets the cost of the merging road as its answer.\n\n");
    printf("| road | cost | groups merged | pairs finished | pairs x cost | running sum |\n|:---:|:---:|:---|:---:|:---:|:---:|\n");
    vector<int> ord(G.size());
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return G[x].w < G[y].w; });
    D d(N);
    vector<int> sz(N + 1, 1);
    long long sum = 0;
    for (int i : ord) {
        int a = d.f(G[i].a), b = d.f(G[i].b);
        if (a == b) continue;
        string ga, gb;
        for (int v = 1; v <= N; ++v) { if (d.f(v) == a) ga += (ga.empty() ? "" : ",") + to_string(v); if (d.f(v) == b) gb += (gb.empty() ? "" : ",") + to_string(v); }
        long long pairs = (long long)sz[a] * sz[b];
        sum += pairs * G[i].w;
        d.p[a] = b; sz[b] += sz[a];
        printf("| %s | %d | {%s} + {%s} | %lld | %lld | %lld |\n", name(i).c_str(), G[i].w, ga.c_str(), gb.c_str(), pairs, pairs * G[i].w, sum);
    }
    printf("\nThe pair counts 1, 2, 1, 2 and 9 add up to 15, which is every pair of six towns. The sum is %lld. Example: towns 1 and 6 meet only when road 3-4 (cost 5) joins {1,2,3} with {4,5,6}, so their bottleneck is 5. Roads such as 1-3 or 3-5 never merge two groups, so they never decide any pair.\n", sum);
}
