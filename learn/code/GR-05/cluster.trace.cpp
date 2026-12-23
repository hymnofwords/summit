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
    printf("Clustering the same six towns by Kruskal (single linkage). Each merge lowers the number of groups by one; the cost of the merge is the gap between the two groups.\n\n");
    printf("| merge | road | cost | groups after |\n|:---:|:---:|:---:|:---|\n");
    vector<int> ord(G.size());
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) { return G[x].w < G[y].w; });
    D d(N);
    int merge = 0;
    for (int i : ord)
        if (d.u(G[i].a, G[i].b)) printf("| %d | %s | %d | %s |\n", ++merge, name(i).c_str(), G[i].w, groups(d).c_str());
    printf("\nWant k groups? Stop after N - k merges. With k = 3 stop after merge 3 (groups {1,2,3} {4,5} {6}); the next merge costs 4, so the spacing is 4. With k = 2 stop after merge 4: groups {1,2,3} {4,5,6} and spacing 5. With k = 6 nothing is merged: the spacing is the cheapest road, 2.\n");
}
