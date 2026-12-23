#include <bits/stdc++.h>
using namespace std;
// Running example: 9 towns, roads 1-2 1-3 2-4 2-5 5-6 5-7 3-8 8-9.
const vector<pair<int, int>> E = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
const int N = 9;
vector<vector<int>> g(N + 1);
vector<int> bfs(int s, vector<int>& par) {
    vector<int> d(N + 1, -1), q = {s};
    d[s] = 0, par.assign(N + 1, 0);
    for (size_t i = 0; i < q.size(); ++i)
        for (int v : g[q[i]])
            if (d[v] < 0) d[v] = d[q[i]] + 1, par[v] = q[i], q.push_back(v);
    return d;
}
int far(const vector<int>& d) { return int(max_element(d.begin() + 1, d.end()) - d.begin()); }
int main() {
    for (auto [a, b] : E) g[a].push_back(b), g[b].push_back(a);
    for (int v = 1; v <= N; ++v) sort(g[v].begin(), g[v].end());
    vector<int> p1, p2;
    auto d1 = bfs(4, p1);
    int a = far(d1);
    auto d2 = bfs(a, p2);
    int b = far(d2);
    printf("Roads: 1-2, 1-3, 2-4, 2-5, 5-6, 5-7, 3-8, 8-9. Start the first pass at town 4 (any town would do).\n\n");
    printf("| town | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |\n|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    printf("| pass 1: distance from 4 |");
    for (int v = 1; v <= N; ++v) printf(" %d |", d1[v]);
    printf("\n| pass 2: distance from %d |", a);
    for (int v = 1; v <= N; ++v) printf(" %d |", d2[v]);
    printf("\n\nPass 1 ends at town %d (distance %d), the farthest town from 4. Pass 2 starts there and ends at town %d (distance %d). The diameter is %d roads.\n\n", a, d1[a], b, d2[b], d2[b]);
    vector<int> path;
    for (int v = b; v; v = p2[v]) path.push_back(v);
    printf("The path walked back from %d to %d: ", b, a);
    for (size_t i = 0; i < path.size(); ++i) printf("%s%d", i ? " - " : "", path[i]);
    printf(". Its middle is town %d, the centre.\n\n", path[path.size() / 2]);
    // height DP rooted at 1
    vector<int> par(N + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<int> h(N + 1, 0), through(N + 1, 0), top1(N + 1, 0), top2(N + 1, 0);
    printf("The same answer by dynamic programming, root 1. Heights are measured in roads; `through` is the longest path whose highest town is the one in the row.\n\n");
    printf("| town | children | longest chain down (height) | two longest chains from its children | longest path with this town on top |\n|:---:|:---|:---:|:---|:---:|\n");
    int best = 0;
    for (int i = N - 1; i >= 0; --i) {
        int v = ord[i];
        vector<int> hs;
        string kids;
        for (int c : g[v])
            if (c != par[v]) hs.push_back(h[c] + 1), kids += (kids.empty() ? "" : ", ") + to_string(c);
        sort(hs.rbegin(), hs.rend());
        h[v] = hs.empty() ? 0 : hs[0];
        through[v] = (hs.size() > 0 ? hs[0] : 0) + (hs.size() > 1 ? hs[1] : 0);
        best = max(best, through[v]);
        string two = hs.empty() ? "none" : (hs.size() == 1 ? to_string(hs[0]) : to_string(hs[0]) + " and " + to_string(hs[1]));
        printf("| %d | %s | %d | %s | %d |\n", v, kids.empty() ? "none" : kids.c_str(), h[v], two.c_str(), through[v]);
    }
    printf("\nThe largest value in the last column is %d, which agrees with the two passes. It sits at town 1: the two longest chains below town 1 go through 2 and through 3 and each has 3 roads.\n", best);
}
