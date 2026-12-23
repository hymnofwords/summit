// Deadlock check, teaching version: cycle detection in a directed graph with three colours.
// Input: n m, then m lines a b meaning "process a waits for process b" (a may wait for itself).
// Output: YES if the processes can wait for each other in a circle, otherwise NO.
#include <iostream>
#include <vector>
// [region solve]
enum Colour { WHITE, GREY, BLACK };     // not visited, on the current path, completely finished

bool hasCycle(int v, const std::vector<std::vector<int>>& adj, std::vector<Colour>& colour) {
    colour[v] = GREY;                                // v is now on the path we are walking
    for (int w : adj[v]) {
        if (colour[w] == GREY) return true;          // w is on the current path: following arrows leads back to it
        if (colour[w] == WHITE && hasCycle(w, adj, colour)) return true;
        // a BLACK node is finished and was already known not to lead back to any grey node
    }
    colour[v] = BLACK;
    return false;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
    }
    std::vector<Colour> colour(n + 1, WHITE);
    bool found = false;
    for (int v = 1; v <= n && !found; ++v)
        if (colour[v] == WHITE) found = hasCycle(v, adj, colour);
    std::cout << (found ? "YES" : "NO") << "\n";
}
