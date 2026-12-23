// Dismantling roads, teaching version: reverse-delete, the cycle rule applied one road at a time.
// Input: n m, then m roads a b w (upkeep w); the network is connected. Roads are examined from the dearest to the cheapest
// (equal upkeep: the road that appears later in the input first). A road is closed if the remaining roads still connect all towns.
// Output: "closed saved" (how many roads were closed and the total upkeep saved).
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Road { int a, b; long long w; bool open; };

// Counts the towns reachable from town 1 over the roads that are still open.
int reachable(int n, const std::vector<Road>& roads) {
    std::vector<std::vector<int>> adj(n + 1);
    for (const Road& r : roads)
        if (r.open) {
            adj[r.a].push_back(r.b);
            adj[r.b].push_back(r.a);
        }
    std::vector<bool> seen(n + 1, false);
    std::vector<int> stack = {1};
    seen[1] = true;
    int count = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        ++count;
        for (int u : adj[v])
            if (!seen[u]) seen[u] = true, stack.push_back(u);
    }
    return count;
}

std::pair<int, long long> dismantle(int n, std::vector<Road> roads) {
    std::vector<int> order(roads.size());
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int x, int y) { return roads[x].w > roads[y].w; });
    // stable_sort keeps input order among equals; reverse each run of equals so that later roads come first
    for (size_t i = 0; i < order.size();) {
        size_t j = i;
        while (j < order.size() && roads[order[j]].w == roads[order[i]].w) ++j;
        std::reverse(order.begin() + i, order.begin() + j);
        i = j;
    }
    int closed = 0;
    long long saved = 0;
    for (int id : order) {
        roads[id].open = false;                             // try closing it
        if (reachable(n, roads) == n) {
            ++closed;
            saved += roads[id].w;
        } else {
            roads[id].open = true;                          // it was the only way across some cut: keep it
        }
    }
    return {closed, saved};
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) {
        std::cin >> r.a >> r.b >> r.w;
        r.open = true;
    }
    auto [closed, saved] = dismantle(n, roads);
    std::cout << closed << " " << saved << "\n";
}
