// How many regions does a planar drawing cut the plane into? Only counts are needed.
#include <iostream>
#include <numeric>
#include <vector>

// [region count]
struct Groups {
    std::vector<int> boss;
    int count;
    explicit Groups(int n) : boss(n), count(n) { std::iota(boss.begin(), boss.end(), 0); }
    int find(int v) {
        while (boss[v] != v) v = boss[v] = boss[boss[v]];  // path halving
        return v;
    }
    void join(int u, int v) {
        u = find(u), v = find(v);
        if (u != v) boss[u] = v, --count;
    }
};

// Planar drawing with n vertices and m edges. Usage: regions = m - n + pieces + 1.
int main() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    long long skip = 0;
    for (int i = 0; i < 2 * n; ++i) std::cin >> skip;  // positions are not needed
    Groups pieces(n);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        pieces.join(u - 1, v - 1);
    }
    std::cout << m - n + pieces.count + 1 << '\n';  // includes the outside
}
// [endregion]
