// Mass merge, teaching version: union by size with path compression on a big input.
// Input: n m, then m pairs a b. Output: the number of groups at the end, and how many pairs joined two people
// who were already in the same group when the pair was read.
#include <cstdio>
#include <numeric>
#include <utility>
#include <vector>
// [region solve]
struct DSU {
    std::vector<int> parent, size;
    explicit DSU(int n) : parent(n + 1), size(n + 1, 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];                  // path halving, no recursion: safe for chains of 10^6
            x = parent[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};
// [endregion]

int main() {
    int n, m;
    std::scanf("%d %d", &n, &m);
    DSU dsu(n);
    int groups = n, wasted = 0;
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::scanf("%d %d", &a, &b);
        if (dsu.unite(a, b)) --groups;
        else ++wasted;
    }
    std::printf("%d %d\n", groups, wasted);
}
