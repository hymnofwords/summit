// Graph facts from an edge list, teaching version.
// Input: n and m (1 <= n <= 10^5, 0 <= m <= 2*10^5), then m lines "u v" (1 <= u, v <= n). Loops (u = v) and repeated pairs may occur.
// Output: four numbers on one line: the number of loops, the number of extra copies of repeated pairs, the largest degree, the number of isolated nodes.
// A loop adds 2 to the degree of its node.
#include <algorithm>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

// [region solve]
struct Facts { int loops, extraCopies, maxDegree, isolated; };

Facts analyse(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<int> degree(n + 1, 0);
    std::map<std::pair<int, int>, int> copies;        // how often each pair {a, b} with a < b is listed
    Facts f = {0, 0, 0, 0};
    for (auto [u, v] : edges) {
        if (u == v) { ++f.loops; degree[u] += 2; continue; }
        ++degree[u];
        ++degree[v];
        ++copies[{std::min(u, v), std::max(u, v)}];
    }
    for (auto& [pair, count] : copies) f.extraCopies += count - 1;
    for (int v = 1; v <= n; ++v) {
        f.maxDegree = std::max(f.maxDegree, degree[v]);
        if (degree[v] == 0) ++f.isolated;
    }
    return f;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    Facts f = analyse(n, edges);
    std::cout << f.loops << " " << f.extraCopies << " " << f.maxDegree << " " << f.isolated << "\n";
}
