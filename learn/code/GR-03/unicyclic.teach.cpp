// The one extra cable, teaching version: find the loop in a connected network that has exactly one loop, by peeling leaves.
// Input: n, then n cables a b. The network is connected, so it is a tree plus exactly one cable
// (the extra cable may join a room to itself or repeat a cable that is already there).
// Output: the number of rooms on the loop, then those rooms in increasing order.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
// Rooms on the single loop: keep removing rooms with only one cable left; whatever cannot be removed is the loop.
std::vector<int> loopRooms(int n, const std::vector<std::pair<int, int>>& cables) {
    std::vector<std::vector<int>> adj(n + 1);
    std::vector<int> degree(n + 1, 0);
    for (auto [a, b] : cables) {
        adj[a].push_back(b);
        adj[b].push_back(a);
        ++degree[a];
        ++degree[b];                                          // a cable from a room to itself adds 2 to that room's degree
    }
    std::vector<int> queue;
    std::vector<char> removed(n + 1, 0);
    for (int v = 1; v <= n; ++v)
        if (degree[v] == 1) queue.push_back(v);
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        removed[v] = 1;
        for (int w : adj[v])
            if (!removed[w] && --degree[w] == 1) queue.push_back(w);
    }
    std::vector<int> rooms;
    for (int v = 1; v <= n; ++v)
        if (!removed[v]) rooms.push_back(v);
    return rooms;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> cables(n);
    for (auto& c : cables) std::cin >> c.first >> c.second;
    std::vector<int> rooms = loopRooms(n, cables);
    std::cout << rooms.size() << "\n";
    for (size_t i = 0; i < rooms.size(); ++i) std::cout << rooms[i] << (i + 1 < rooms.size() ? " " : "\n");
}
