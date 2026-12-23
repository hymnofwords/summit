#include <bits/stdc++.h>
using namespace std;
// List or matrix? For three graphs on 1000 nodes: the memory each needs, and the work for the two most common questions.
int main() {
    printf("| edges | memory, lists (ints) | memory, matrix (cells) | list all neighbours of a node, lists | same, matrix | is u-v an edge, lists | same, matrix |\n|---:|---:|---:|---:|---:|---:|---:|\n");
    const int n = 1000;
    for (int m : {2000, 20000, 200000}) {
        mt19937_64 rng(77 + m);
        vector<vector<int>> adj(n + 1);
        set<pair<int, int>> used;
        while ((int)used.size() < m) {
            int u = 1 + rng() % n, v = 1 + rng() % n;
            if (u == v) continue;
            if (u > v) swap(u, v);
            if (!used.insert({u, v}).second) continue;
            adj[u].push_back(v); adj[v].push_back(u);
        }
        long long memLists = 0, scan = 0, test = 0;
        for (int v = 1; v <= n; ++v) memLists += adj[v].size();
        for (int v = 1; v <= n; ++v) scan += adj[v].size();           // steps to walk through all lists once
        for (int v = 1; v <= n; ++v) test += (adj[v].size() + 1) / 2; // average steps to look for one edge at v when it is a list scan
        printf("| %d | %lld | %d | %.1f | %d | %.1f | 1 |\n", m, memLists, n * n, (double)scan / n, n, (double)test / n);
    }
}
