#include <bits/stdc++.h>
using namespace std;
// Dijkstra on a graph with 5 towns: 1-2 (4), 1-3 (1), 3-2 (2), 2-4 (1), 3-4 (5), 4-5 (3). Start at town 1.
int main() {
    struct E { int a, b, w; };
    vector<E> es = {{1, 2, 4}, {1, 3, 1}, {3, 2, 2}, {2, 4, 1}, {3, 4, 5}, {4, 5, 3}};
    int n = 5;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto e : es) { adj[e.a].push_back({e.b, e.w}); adj[e.b].push_back({e.a, e.w}); }
    vector<long long> dist(n + 1, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
    dist[1] = 0; heap.push({0, 1});
    printf("Roads (town town length): 1 2 4, 1 3 1, 3 2 2, 2 4 1, 3 4 5, 4 5 3. Each heap entry is written distance:town.\n\n| step | taken from the heap | what happens | heap afterwards (smallest first) |\n|:---:|:---:|:---|:---|\n");
    int step = 0;
    while (!heap.empty()) {
        auto [d, v] = heap.top(); heap.pop();
        string what;
        if (d > dist[v]) what = "stale: town " + to_string(v) + " already has " + to_string(dist[v]) + ", skip";
        else {
            for (auto [u, w] : adj[v])
                if (d + w < dist[u]) {
                    dist[u] = d + w; heap.push({dist[u], u});
                    what += (what.empty() ? "" : "; ") + string("town ") + to_string(u) + " now " + to_string(dist[u]);
                }
            if (what.empty()) what = "settled at " + to_string(d) + ", nothing improves";
            else what = "settled at " + to_string(d) + ": " + what;
        }
        auto copy = heap; string rest;
        while (!copy.empty()) { rest += (rest.empty() ? "" : " ") + to_string(copy.top().first) + ":" + to_string(copy.top().second); copy.pop(); }
        printf("| %d | %lld:%d | %s | %s |\n", ++step, d, v, what.c_str(), rest.empty() ? "empty" : rest.c_str());
    }
    printf("\nFinal distances from town 1, towns 1 to 5: ");
    for (int v = 1; v <= n; ++v) printf("%lld ", dist[v]);
    printf("\nTown 2 was first reached at 4 along the direct road, then at 3 through town 3. Its old entry 4:2 stayed in the heap and was skipped when it came out. Town 4 had the same story with 6 and 4. Towns come out of the heap in order of distance: 0, 1, 3, 4, 7.\n");
}
