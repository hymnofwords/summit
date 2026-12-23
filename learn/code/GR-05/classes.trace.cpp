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
    printf("The same roads, one cost class at a time. A road is a **candidate** when its ends are in different groups *before the class starts*; the class **takes** as many as it can without a cycle.\n\n");
    printf("| cost | roads of this cost | groups before the class | candidates | taken | ways to choose | groups after |\n|:---:|:---|:---|:---:|:---:|:---:|:---|\n");
    vector<int> ord(G.size());
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return G[x].w < G[y].w; });
    D d(N);
    long long ways = 1;
    for (size_t i = 0; i < ord.size();) {
        size_t j = i;
        while (j < ord.size() && G[ord[j]].w == G[ord[i]].w) ++j;
        string before = groups(d), roads;
        vector<int> cand;
        for (size_t k = i; k < j; ++k) {
            roads += (roads.empty() ? "" : ", ") + name(ord[k]);
            if (d.f(G[ord[k]].a) != d.f(G[ord[k]].b)) cand.push_back(ord[k]);
        }
        int taken = 0;
        for (size_t k = i; k < j; ++k) taken += d.u(G[ord[k]].a, G[ord[k]].b);
        // count acyclic subsets of the candidates of size taken, by trying every subset on a fresh union-find over town numbers
        // (the candidate ends were measured before the class, so use the groups as they were: rebuild them)
        D before_d(N);
        for (size_t k = 0; k < i; ++k) before_d.u(G[ord[k]].a, G[ord[k]].b);
        int w = 0, K = cand.size();
        for (int mask = 0; mask < (1 << K); ++mask) {
            if (__builtin_popcount(mask) != taken) continue;
            D t = before_d;
            bool ok = true;
            for (int c = 0; c < K && ok; ++c) if (mask >> c & 1) ok = t.u(G[cand[c]].a, G[cand[c]].b);
            w += ok;
        }
        ways *= w;
        printf("| %d | %s | %s | %d | %d | %d | %s |\n", G[ord[i]].w, roads.c_str(), before.c_str(), (int)cand.size(), taken, w, groups(d).c_str());
        i = j;
    }
    printf("\nThe product of the \"ways to choose\" column is the number of cheapest networks: %lld. Cost 3 has two candidates and room for one, so there are two choices (road 1-2 or road 1-3); every other class has exactly as many candidates as it takes. Cost 6, 7 and 9 have no candidates at all: by then everything is one group.\n", ways);
}
