#include <bits/stdc++.h>
#include "centroid.hpp"
#include "rebuild.hpp"
using namespace std;
int main() {
    // A tree with 10 vertices; the hidden token is at 9.
    const int n = 10, target = 9;
    const vector<pair<int, int>> edges = {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {3, 6}, {6, 7}, {7, 8}, {7, 9}, {9, 10}};
    vector<vector<int>> adj(n + 1);
    for (auto [a, b] : edges) { adj[a].push_back(b); adj[b].push_back(a); }
    vector<int> up(n + 1, 0), order{target};
    for (size_t i = 0; i < order.size(); ++i)
        for (int u : adj[order[i]])
            if (u != up[order[i]]) { up[u] = order[i]; order.push_back(u); }
    cout << "| question | asked vertex | reply |\n|---|---|---|\n";
    int q = 0;
    const int found = CentroidSearch(adj).find([&](int v) {
        cout << "| " << ++q << " | " << v << " | " << (up[v] ? "towards " + to_string(up[v]) : string("found")) << " |\n";
        return up[v];
    });
    cout << "\nThe token is at " << found << ".\n\n";

    // Rebuild a small tree from distances, rooted at 1.
    vector<vector<int>> d(n + 1, vector<int>(n + 1, 100));
    for (int v = 1; v <= n; ++v) d[v][v] = 0;
    for (auto [a, b] : edges) d[a][b] = d[b][a] = 1;
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int asked = 0;
    const vector<int> parent = rebuildTree(n, [&](int a, int b) { ++asked; return d[a][b]; });
    cout << "| vertex | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |\n|---|---|---|---|---|---|---|---|---|---|\n| depth |";
    for (int v = 2; v <= n; ++v) cout << " " << d[1][v] << " |";
    cout << "\n| parent |";
    for (int v = 2; v <= n; ++v) cout << " " << parent[v] << " |";
    cout << "\n\nQuestions: " << asked << ", against " << n * (n - 1) / 2 << " pairs.\n\n";

    // Larger trees with at most two children under each vertex.
    cout << "| n | shape | distance questions | all pairs |\n|---|---|---|---|\n";
    for (int size : {127, 1023})
        for (int shape = 0; shape < 2; ++shape) {
            vector<int> par(size + 1, 0), dep(size + 1, 0);
            mt19937 rng(7);
            vector<int> open{1, 1};
            for (int v = 2; v <= size; ++v) {
                if (shape == 0) par[v] = v / 2;              // complete binary tree
                else {                                       // random, at most two children
                    const int at = rng() % open.size();
                    par[v] = open[at];
                    open.erase(open.begin() + at);
                    open.push_back(v); open.push_back(v);
                }
                dep[v] = dep[par[v]] + 1;
            }
            long long count = 0;
            const auto got = rebuildTree(size, [&](int a, int b) {
                ++count;
                int x = a, y = b, steps = 0;
                while (x != y) { if (dep[x] < dep[y]) swap(x, y); x = par[x]; ++steps; }
                return steps;
            });
            if (got != par) return 1;
            cout << "| " << size << " | " << (shape ? "random" : "complete") << " | " << count << " | " << 1LL * size * (size - 1) / 2 << " |\n";
        }
}
