// Elevator route, teaching version: breadth-first search that remembers who found each floor, then walks back.
// Input: L a b u d (as in the elevator problem: floors 1..L, buttons up u and down d).
// Output: -1 if floor b cannot be reached. Otherwise the fewest presses k on the first line and the k + 1 floors visited
// (from a to b) on the second line. If several shortest routes exist, print the one that is smallest when compared floor by floor.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
std::vector<int> shortestRoute(int floors, int from, int to, int up, int down) {
    std::vector<int> parent(floors + 1, 0);       // parent[y] = the floor we pressed a button on to reach y; 0 = not reached
    std::vector<int> queue = {from};
    parent[from] = from;                          // the start is its own parent: that marks it as found
    for (size_t head = 0; head < queue.size() && parent[to] == 0; ++head) {
        int x = queue[head];
        int next[2] = {x - down, x + up};         // smaller first, so the first finder is the smaller route
        for (int y : next)
            if (y >= 1 && y <= floors && parent[y] == 0) { parent[y] = x; queue.push_back(y); }
    }
    if (parent[to] == 0) return {};
    std::vector<int> route;
    for (int x = to; x != from; x = parent[x]) route.push_back(x);   // walk back from the goal to the start
    route.push_back(from);
    std::reverse(route.begin(), route.end());
    return route;
}
// [endregion]

int main() {
    int L, a, b, u, d;
    std::cin >> L >> a >> b >> u >> d;
    std::vector<int> route = shortestRoute(L, a, b, u, d);
    if (route.empty()) { std::cout << -1 << "\n"; return 0; }
    std::cout << route.size() - 1 << "\n";
    for (size_t i = 0; i < route.size(); ++i) std::cout << route[i] << (i + 1 < route.size() ? " " : "\n");
}
