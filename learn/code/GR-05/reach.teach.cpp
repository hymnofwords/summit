// Reach within a limit, teaching version: a Kruskal reconstruction tree and a table of jumps up it.
// Input: n m q, then m roads a b w, then q queries v D.
// Output: for each query, how many towns can be reached from town v (v included) using only roads of cost at most D.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Road { int a, b; long long w; };

struct ReconstructionTree {
    int n, nodes, LOG = 20;
    std::vector<long long> value;                           // leaf: 0; merge node: the cost of the road that made the merge
    std::vector<int> leaves;                                // towns below each node
    std::vector<std::vector<int>> up;                       // up[j][x] = the 2^j-th parent of x (0 = none)
    std::vector<int> parent;                                // DSU over the nodes: the root is always the newest node

    ReconstructionTree(int towns, std::vector<Road> roads) : n(towns), nodes(towns) {
        std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
        int cap = 2 * n + 1;
        value.assign(cap, 0);
        leaves.assign(cap, 0);
        parent.resize(cap);
        std::iota(parent.begin(), parent.end(), 0);
        up.assign(LOG, std::vector<int>(cap, 0));
        for (int v = 1; v <= n; ++v) leaves[v] = 1;
        for (const Road& r : roads) {
            int a = find(r.a), b = find(r.b);
            if (a == b) continue;
            int x = ++nodes;                                // a new node above both groups
            value[x] = r.w;
            leaves[x] = leaves[a] + leaves[b];
            parent[a] = parent[b] = x;
            up[0][a] = up[0][b] = x;
        }
        for (int j = 1; j < LOG; ++j)
            for (int x = 1; x <= nodes; ++x) up[j][x] = up[j - 1][up[j - 1][x]];
    }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

    int reach(int v, long long limit) const {
        for (int j = LOG - 1; j >= 0; --j) {
            int a = up[j][v];
            if (a != 0 && value[a] <= limit) v = a;         // jump while the ancestor was made by a road we may use
        }
        return leaves[v];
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
        int v;
        long long limit;
        std::cin >> v >> limit;
        std::cout << tree.reach(v, limit) << "\n";
    }
}
