#include <bits/stdc++.h>
using namespace std;
// Random roads between 100000 nodes: how many groups, and how large is the largest, as the number of roads grows?
int main() {
    int n = 100000; mt19937_64 rng(3);
    printf("| roads | roads per node | groups | largest group | nodes that are alone |\n|---:|---:|---:|---:|---:|\n");
    vector<pair<int, int>> all;
    for (int i = 0; i < 300000; ++i) all.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n)});
    for (int m : {20000, 40000, 50000, 60000, 100000, 300000}) {
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; ++i) { adj[all[i].first].push_back(all[i].second); adj[all[i].second].push_back(all[i].first); }
        vector<char> seen(n + 1, 0); int groups = 0, biggest = 0, alone = 0;
        for (int s = 1; s <= n; ++s) { if (seen[s]) continue; ++groups; vector<int> st = {s}; seen[s] = 1; int size = 0;
            while (!st.empty()) { int v = st.back(); st.pop_back(); ++size; for (int w : adj[v]) if (!seen[w]) { seen[w] = 1; st.push_back(w); } }
            biggest = max(biggest, size); alone += size == 1; }
        printf("| %d | %.2f | %d | %d | %d |\n", m, (double)m / n, groups, biggest, alone);
    }
}
