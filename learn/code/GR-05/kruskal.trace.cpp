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
    printf("Roads (town town cost): 1-2 3, 1-3 3, 2-3 2, 2-4 7, 3-4 5, 3-5 6, 4-5 4, 4-6 9, 5-6 4. Sorted by cost, equal costs in input order.\n\n");
    printf("| step | road | cost | groups before | verdict | total so far |\n|:---:|:---:|:---:|:---|:---|:---:|\n");
    vector<int> ord(G.size());
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return G[x].w < G[y].w; });
    D d(N);
    int total = 0, taken = 0, step = 0;
    for (int i : ord) {
        string before = groups(d);
        bool ok = d.f(G[i].a) != d.f(G[i].b);
        string verdict;
        if (taken == N - 1) verdict = "not looked at: the tree is complete";
        else if (ok) { d.u(G[i].a, G[i].b); total += G[i].w; ++taken; verdict = "take (joins two groups)"; }
        else verdict = "skip (both ends already together)";
        printf("| %d | %s | %d | %s | %s | %d |\n", ++step, name(i).c_str(), G[i].w, before.c_str(), verdict.c_str(), total);
    }
    printf("\nThe tree has 5 roads and cost %d. After the fifth pick the last 3 roads are not even tested, which is why a real program stops at n - 1 picks. Road 1-3 was skipped although it costs the same as road 1-2: by then towns 1 and 3 were already linked through town 2.\n", total);
}
