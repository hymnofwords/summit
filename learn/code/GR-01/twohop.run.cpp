#include <bits/stdc++.h>
using namespace std;
// Friends of friends on a sparse graph of 2000 nodes: steps spent clearing a table for every node versus using a stamp array.
int main() {
    const int n = 2000, m = 6000;
    mt19937_64 rng(2027);
    vector<vector<int>> adj(n + 1);
    set<pair<int, int>> used;
    while ((int)used.size() < m) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        if (u == v) continue;
        if (u > v) swap(u, v);
        if (!used.insert({u, v}).second) continue;
        adj[u].push_back(v); adj[v].push_back(u);
    }
    long long walkSteps = 0;
    for (int v = 1; v <= n; ++v) for (int mid : adj[v]) walkSteps += adj[mid].size();
    long long clearSteps = (long long)n * (n + 1);                    // one fresh table of n + 1 flags for every node
    // check that both methods agree
    vector<int> stamp(n + 1, 0);
    long long totalA = 0, totalB = 0;
    for (int v = 1; v <= n; ++v) {
        stamp[v] = v; for (int w : adj[v]) stamp[w] = v;
        for (int mid : adj[v]) for (int w : adj[mid]) if (stamp[w] != v) { stamp[w] = v; ++totalA; }
        vector<bool> blocked(n + 1, false); blocked[v] = true; for (int w : adj[v]) blocked[w] = true;
        for (int mid : adj[v]) for (int w : adj[mid]) if (!blocked[w]) { blocked[w] = true; ++totalB; }
    }
    printf("| graph | steps walking the lists (both methods) | steps clearing the table (cleared version only) | pairs at distance 2 | both methods agree |\n|---|---:|---:|---:|:---:|\n");
    printf("| %d nodes, %d edges | %lld | %lld | %lld | %s |\n", n, m, walkSteps, clearSteps, totalA, totalA == totalB ? "yes" : "NO");
}
