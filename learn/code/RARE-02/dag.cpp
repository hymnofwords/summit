#include <algorithm>
#include <array>
#include "io.hpp"

// [region dag]
// Acyclic graphs only. idom(v) = lowest common ancestor, in the tree built so far,
// of all reachable predecessors of v.
std::vector<int> dag_dominators(const std::vector<std::vector<int>>& out, int root) {
    constexpr int LOG = 18;  // enough for 2^18 = 262144 vertices
    int n = int(out.size());
    std::vector<int> waiting(n, 0), order, depth(n, 0), idom(n, -1);
    std::vector<std::vector<int>> in(n);
    for (int v = 0; v < n; ++v)
        for (int to : out[v]) ++waiting[to], in[to].push_back(v);
    for (int v = 0; v < n; ++v)
        if (!waiting[v]) order.push_back(v);
    for (int i = 0; i < int(order.size()); ++i)  // topological order
        for (int to : out[order[i]])
            if (--waiting[to] == 0) order.push_back(to);
    std::vector<std::array<int, LOG>> up(n);
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) std::swap(a, b);
        for (int j = LOG - 1; j >= 0; --j)
            if (depth[a] - (1 << j) >= depth[b]) a = up[a][j];
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; --j)
            if (up[a][j] != up[b][j]) a = up[a][j], b = up[b][j];
        return up[a][0];
    };
    for (int v : order) {
        int d = v == root ? root : -1;
        if (v != root)
            for (int p : in[v])
                if (idom[p] >= 0) d = d < 0 ? p : lca(d, p);
        if (d < 0) continue;  // unreachable from the root
        idom[v] = d;
        depth[v] = v == root ? 0 : depth[d] + 1;
        up[v][0] = d;  // a new leaf: its whole table can be filled now
        for (int j = 1; j < LOG; ++j) up[v][j] = up[up[v][j - 1]][j - 1];
    }
    return idom;
}
// [endregion]

int main() {
    Input g = read_graph();
    print_idom(dag_dominators(g.out, g.s));
}
