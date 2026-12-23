// Sum over all pairs, teaching version: Kruskal, and every merge finishes a whole block of pairs at once.
// Input: n m, then m roads a b w (w <= 10^6); the graph is connected.
// Output: the sum, over all unordered pairs of towns, of the smallest possible dearest road on a route between them.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Road { int a, b; long long w; };

long long sumOfBottlenecks(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    std::vector<int> parent(n + 1), size(n + 1, 1);
    std::iota(parent.begin(), parent.end(), 0);
    auto find = [&](int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    };
    long long total = 0;
    for (const Road& r : roads) {
        int a = find(r.a), b = find(r.b);
        if (a == b) continue;
        total += r.w * size[a] * size[b];                   // every pair (one town from each side) has bottleneck exactly r.w
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
    return total;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << sumOfBottlenecks(n, roads) << "\n";
}
