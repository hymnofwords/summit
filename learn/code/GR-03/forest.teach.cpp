// Is the cable network a forest, teaching version: cycle detection in an undirected graph by depth-first search.
// Input: n m, then m two-way cables a b (a cable may join a room to itself, and two rooms may have several cables).
// Output: YES if some cables form a closed loop, otherwise NO.
#include <iostream>
#include <vector>
// [region solve]
struct Cable { int to, id; };

// True if a cycle is found from v. parentCable is the cable we came through; we must not walk straight back along it.
bool hasCycle(int v, int parentCable, const std::vector<std::vector<Cable>>& adj, std::vector<char>& seen) {
    seen[v] = 1;
    for (Cable c : adj[v]) {
        if (c.id == parentCable) continue;                    // the same cable back to where we came from is not a loop
        if (seen[c.to]) return true;                          // another way to an already visited room: a cycle
        if (hasCycle(c.to, c.id, adj, seen)) return true;
    }
    return false;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<Cable>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }
    std::vector<char> seen(n + 1, 0);
    bool found = false;
    for (int v = 1; v <= n && !found; ++v)
        if (!seen[v]) found = hasCycle(v, -1, adj, seen);
    std::cout << (found ? "YES" : "NO") << "\n";
}
