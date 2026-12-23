// Bus timetable, teaching version: Dijkstra on arrival times, with departures that may only be taken after you arrive.
// Input: n m, then m buses a b s e: the bus leaves town a at time s and reaches town b at time e (s <= e).
// You are in town 1 at time 0, may wait anywhere, and changes between buses take no time.
// Output: the earliest time you can be in town n (0 when n = 1), or -1 if you cannot get there.
#include <array>
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Bus { int to; long long leaves, arrives; };

long long earliestArrival(const std::vector<std::vector<Bus>>& adj, int source, int target) {
    const long long INF = 4e18;
    std::vector<long long> best(adj.size(), INF);                  // best[v] = earliest time you can be at v
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> heap;
    best[source] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        auto [t, v] = heap.top();
        heap.pop();
        if (t > best[v]) continue;
        for (Bus b : adj[v])
            if (b.leaves >= t && b.arrives < best[b.to]) {         // you can board only if you are there when it leaves
                best[b.to] = b.arrives;
                heap.push({b.arrives, b.to});
            }
    }
    return best[target] == INF ? -1 : best[target];
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<Bus>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long s, e;
        std::cin >> a >> b >> s >> e;
        adj[a].push_back({b, s, e});
    }
    std::cout << earliestArrival(adj, 1, n) << "\n";
}
