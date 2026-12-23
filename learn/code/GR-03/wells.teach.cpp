// Wells and villages, teaching version: multi-source breadth-first search on a graph.
// Input: n m k d, then k distinct village numbers that have a well, then m two-way paths a b.
// Output: how many villages (wells included) are at most d paths away from some well.
#include <iostream>
#include <vector>
// [region solve]
// How many nodes are within `limit` steps of some source.
int countWithin(const std::vector<std::vector<int>>& adj, const std::vector<int>& sources, long long limit) {
    std::vector<int> dist(adj.size(), -1), queue;
    for (int s : sources) { dist[s] = 0; queue.push_back(s); }
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        if (dist[v] == limit) continue;                       // nothing beyond this distance counts, so stop spreading
        for (int w : adj[v])
            if (dist[w] == -1) { dist[w] = dist[v] + 1; queue.push_back(w); }
    }
    return (int)queue.size();                                 // every queued node was reached within the limit
}
// [endregion]

int main() {
    int n, m, k;
    long long d;
    std::cin >> n >> m >> k >> d;
    std::vector<int> wells(k);
    for (int& x : wells) std::cin >> x;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    std::cout << countWithin(adj, wells, d) << "\n";
}
