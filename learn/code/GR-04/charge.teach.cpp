// Fuel stops, teaching version: Dijkstra on states (town, litres in the tank).
// Input: n m C, then the price p_1 .. p_n of one litre in each town, then m two-way roads u v len (len litres to drive).
// The tank holds at most C litres and starts empty at town 1. Output: the least money needed to reach town n, or -1.
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Road { int to, len; };

long long cheapestTrip(const std::vector<std::vector<Road>>& adj, const std::vector<int>& price, int capacity, int goal) {
    const long long INF = 4e18;
    int n = adj.size() - 1;
    auto id = [&](int town, int fuel) { return town * (capacity + 1) + fuel; };      // one number per state
    std::vector<long long> dist((n + 1) * (capacity + 1), INF);
    using Entry = std::pair<long long, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> heap;
    dist[id(1, 0)] = 0;
    heap.push({0, id(1, 0)});
    while (!heap.empty()) {
        auto [d, s] = heap.top();
        heap.pop();
        if (d > dist[s]) continue;
        int town = s / (capacity + 1), fuel = s % (capacity + 1);
        if (town == goal) return d;                                // the first time any state of the goal town is taken out
        if (fuel < capacity && d + price[town] < dist[id(town, fuel + 1)]) {   // buy one litre
            dist[id(town, fuel + 1)] = d + price[town];
            heap.push({dist[id(town, fuel + 1)], id(town, fuel + 1)});
        }
        for (Road r : adj[town])                                   // drive along a road
            if (r.len <= fuel && d < dist[id(r.to, fuel - r.len)]) {
                dist[id(r.to, fuel - r.len)] = d;
                heap.push({d, id(r.to, fuel - r.len)});
            }
    }
    return -1;
}
// [endregion]

int main() {
    int n, m, capacity;
    std::cin >> n >> m >> capacity;
    std::vector<int> price(n + 1);
    for (int i = 1; i <= n; ++i) std::cin >> price[i];
    std::vector<std::vector<Road>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, len;
        std::cin >> u >> v >> len;
        adj[u].push_back({v, len});
        adj[v].push_back({u, len});
    }
    std::cout << cheapestTrip(adj, price, capacity, n) << "\n";
}
