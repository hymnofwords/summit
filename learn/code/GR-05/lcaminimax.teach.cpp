// Minimax by LCA, teaching version: in the reconstruction tree the answer for two towns sits at their lowest common ancestor.
// Input: n m q, then m roads a b w, then q queries a b.
// Output: for each query, the smallest possible dearest road on a route from a to b (0 if a = b), or -1 if no route exists.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Road { int a, b; long long w; };

struct ReconstructionTree {
    int n, nodes, LOG = 20;
    std::vector<long long> value;
    std::vector<int> depth, parent;
    std::vector<std::vector<int>> up;

    ReconstructionTree(int towns, std::vector<Road> roads) : n(towns), nodes(towns) {
        std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
        int cap = 2 * n + 1;
        value.assign(cap, 0);
        depth.assign(cap, 0);
        parent.resize(cap);
        std::iota(parent.begin(), parent.end(), 0);
        up.assign(LOG, std::vector<int>(cap, 0));
        for (const Road& r : roads) {
            int a = find(r.a), b = find(r.b);
            if (a == b) continue;
            int x = ++nodes;
            value[x] = r.w;
            parent[a] = parent[b] = x;
            up[0][a] = up[0][b] = x;
        }
        for (int x = nodes; x >= 1; --x)                    // parents have larger numbers, so go from the top down
            depth[x] = up[0][x] ? depth[up[0][x]] + 1 : 0;
        for (int j = 1; j < LOG; ++j)
            for (int x = 1; x <= nodes; ++x) up[j][x] = up[j - 1][up[j - 1][x]];
    }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

    long long minimax(int a, int b) {
        if (a == b) return 0;
        if (find(a) != find(b)) return -1;                  // different trees of the forest
        if (depth[a] < depth[b]) std::swap(a, b);
        for (int j = LOG - 1; j >= 0; --j)
            if (depth[a] - (1 << j) >= depth[b]) a = up[j][a];
        if (a == b) return value[a];
        for (int j = LOG - 1; j >= 0; --j)
            if (up[j][a] != up[j][b]) a = up[j][a], b = up[j][b];
        return value[up[0][a]];
    }
};
// [endregion]

int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    ReconstructionTree tree(n, roads);
    for (int i = 0; i < q; ++i) {
        int a, b;
        std::cin >> a >> b;
        std::cout << tree.minimax(a, b) << "\n";
    }
}
