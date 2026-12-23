#include <bits/stdc++.h>
using namespace std;
// Breadth-first search layer by layer: 8 nodes, roads 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-7; node 8 stands alone.
int main() {
    int n = 8; vector<vector<int>> adj(n + 1);
    int e[8][2] = {{1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {6, 7}};
    for (auto& p : e) { adj[p[0]].push_back(p[1]); adj[p[1]].push_back(p[0]); }
    vector<int> dist(n + 1, -1), q = {1}; dist[1] = 0;
    printf("roads: 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-7; node 8 has no road; start at 1\n\n| take from queue | its neighbours | newly found (distance) | queue after |\n|:---:|:---|:---|:---|\n");
    for (size_t head = 0; head < q.size(); ++head) {
        int v = q[head]; string nb, nw;
        for (int w : adj[v]) { nb += (nb.empty() ? "" : ", ") + to_string(w); if (dist[w] == -1) { dist[w] = dist[v] + 1; q.push_back(w); nw += (nw.empty() ? "" : ", ") + to_string(w) + " (" + to_string(dist[w]) + ")"; } }
        string rest; for (size_t i = head + 1; i < q.size(); ++i) rest += (rest.empty() ? "" : " ") + to_string(q[i]);
        printf("| %d | %s | %s | %s |\n", v, nb.c_str(), nw.empty() ? "none" : nw.c_str(), rest.empty() ? "empty" : rest.c_str());
    }
    printf("\nDistances from node 1, nodes 1 to 8: "); for (int v = 1; v <= n; ++v) printf("%d ", dist[v]);
    printf("\nThe queue always holds nodes of at most two different distances, in increasing order; node 8 was never reached, so it keeps -1.\n");
}
