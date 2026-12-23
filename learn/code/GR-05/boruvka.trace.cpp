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
    printf("The same roads, Borůvka. In each round every group looks for its cheapest road to another group (equal costs: the road listed first).\n\n");
    D d(N);
    int total = 0, round = 0, groupsLeft = N;
    while (groupsLeft > 1) {
        ++round;
        printf("**Round %d.** Groups at the start: %s\n\n| group | cheapest road leaving it |\n|:---|:---|\n", round, groups(d).c_str());
        map<int, int> best;
        for (int i = 0; i < (int)G.size(); ++i) {
            int x = d.f(G[i].a), y = d.f(G[i].b);
            if (x == y) continue;
            for (int g : {x, y}) if (!best.count(g) || G[i].w < G[best[g]].w) best[g] = i;
        }
        vector<int> chosen;
        for (auto& [g, i] : best) {
            string members;
            for (int v = 1; v <= N; ++v) if (d.f(v) == g) members += (members.empty() ? "" : ",") + to_string(v);
            printf("| {%s} | %s (cost %d) |\n", members.c_str(), name(i).c_str(), G[i].w);
            chosen.push_back(i);
        }
        sort(chosen.begin(), chosen.end()); chosen.erase(unique(chosen.begin(), chosen.end()), chosen.end());
        string kept;
        for (int i : chosen) if (d.u(G[i].a, G[i].b)) { total += G[i].w; --groupsLeft; kept += (kept.empty() ? "" : ", ") + name(i); }
        printf("\nRoads added: %s. Several groups chose the same road, so the list of roads is shorter than the list of groups.\n\n", kept.c_str());
    }
    printf("Two rounds, total cost %d. Each round at least halves the number of groups (6 groups became 2, then 2 became 1).\n", total);
}
