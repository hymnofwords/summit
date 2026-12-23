#include <bits/stdc++.h>
using namespace std;
// 0-1 BFS on a graph with 5 nodes: edges 1->2 (1), 1->3 (0), 3->2 (0), 2->4 (1), 3->4 (1), 4->5 (0), 3->5 (1).
int main() {
    struct E { int a, b, c; };
    vector<E> es = {{1, 2, 1}, {1, 3, 0}, {3, 2, 0}, {2, 4, 1}, {3, 4, 1}, {4, 5, 0}, {3, 5, 1}};
    int n = 5;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto e : es) adj[e.a].push_back({e.b, e.c});
    vector<long long> dist(n + 1, LLONG_MAX);
    deque<int> dq = {1}; dist[1] = 0;
    printf("Edges (from to cost): 1 2 1, 1 3 0, 3 2 0, 2 4 1, 3 4 1, 4 5 0, 3 5 1. Start at node 1.\n\n| step | node taken from the front | what it does | deque after (front on the left) |\n|:---:|:---:|:---|:---|\n");
    int step = 0;
    while (!dq.empty()) {
        int v = dq.front(); dq.pop_front();
        string what;
        for (auto [u, c] : adj[v]) {
            if (dist[v] + c < dist[u]) {
                dist[u] = dist[v] + c;
                what += (what.empty() ? "" : "; ") + string("node ") + to_string(u) + " now " + to_string(dist[u]) + (c ? " (back)" : " (front)");
                if (c) dq.push_back(u); else dq.push_front(u);
            }
        }
        string rest;
        for (int x : dq) rest += (rest.empty() ? "" : " ") + to_string(x) + ":" + to_string(dist[x]);
        printf("| %d | %d (dist %lld) | %s | %s |\n", ++step, v, dist[v], what.empty() ? "nothing improves" : what.c_str(), rest.empty() ? "empty" : rest.c_str());
    }
    printf("\nFinal distances from node 1, nodes 1 to 5: ");
    for (int v = 1; v <= n; ++v) printf("%lld ", dist[v]);
    printf("\nNode 2 was first reached at cost 1 from node 1 and later improved to 0 through node 3, so it sits in the deque twice: the new copy at the front and the old copy that is now out of date. When the old copy reaches the front, its distance is already 0 and nothing improves. The deque never held more than two different distances at once.\n");
}
