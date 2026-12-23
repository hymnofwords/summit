// Neighbour lists from an edge list, teaching version (compressed rows).
// Input: n and m (1 <= n <= 10^5, 0 <= m <= 2*10^5), then m lines "u v": a directed edge from u to v.
// Output: n lines, one per node: the out-degree, then the targets in the order the edges were given.
#include <iostream>
#include <vector>

// [region solve]
struct Rows {
    std::vector<int> start;      // start[v] .. start[v + 1] - 1 are the places of v's edges in "target"
    std::vector<int> target;
};

Rows build(int n, const std::vector<int>& from, const std::vector<int>& to) {
    Rows r;
    r.start.assign(n + 2, 0);
    for (int u : from) ++r.start[u + 1];                          // first count how many edges leave each node
    for (int v = 1; v <= n + 1; ++v) r.start[v] += r.start[v - 1];     // then turn the counts into start positions
    r.target.resize(from.size());
    std::vector<int> next(r.start.begin(), r.start.end());        // next free place for each node
    for (size_t i = 0; i < from.size(); ++i) r.target[next[from[i]]++] = to[i];
    return r;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> from(m), to(m);
    for (int i = 0; i < m; ++i) std::cin >> from[i] >> to[i];
    Rows r = build(n, from, to);
    for (int v = 1; v <= n; ++v) {
        std::cout << r.start[v + 1] - r.start[v];
        for (int i = r.start[v]; i < r.start[v + 1]; ++i) std::cout << " " << r.target[i];
        std::cout << "\n";
    }
}
