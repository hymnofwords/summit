// First redundant link, teaching version: union by size with path compression.
// Input: n m, then m links a b in order. Output: the number of the first link whose two ends were already connected, or 0.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
// [region solve]
struct DSU {
    std::vector<int> parent, size;
    explicit DSU(int n) : parent(n + 1), size(n + 1, 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];                  // path halving
            x = parent[x];
        }
        return x;
    }
    bool unite(int a, int b) {                              // false when a and b were already together
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) std::swap(a, b);             // hang the smaller tree under the larger one
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    DSU dsu(n);
    int answer = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        std::cin >> a >> b;
        if (!dsu.unite(a, b) && answer == 0) answer = i;
    }
    std::cout << answer << "\n";
}
