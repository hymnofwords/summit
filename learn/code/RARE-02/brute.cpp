#include "io.hpp"

// [region reach]
// Which vertices can the source still reach when `closed` is shut? (-1: nothing is shut)
std::vector<char> reach(const Input& g, int closed) {
    std::vector<char> seen(g.n, 0);
    if (g.s == closed) return seen;
    std::vector<int> todo{g.s};
    seen[g.s] = 1;
    while (!todo.empty()) {
        int v = todo.back();
        todo.pop_back();
        for (int to : g.out[v])
            if (to != closed && !seen[to]) seen[to] = 1, todo.push_back(to);
    }
    return seen;
}
// [endregion]

// [region brute]
std::vector<int> brute_idom(const Input& g) {
    std::vector<char> open = reach(g, -1);
    std::vector<std::vector<int>> dom(g.n);  // strict dominators of each vertex
    for (int d = 0; d < g.n; ++d) {
        if (!open[d]) continue;
        std::vector<char> still = reach(g, d);
        for (int v = 0; v < g.n; ++v)
            if (v != d && open[v] && !still[v]) dom[v].push_back(d);
    }
    std::vector<int> idom(g.n, -1);
    idom[g.s] = g.s;
    for (int v = 0; v < g.n; ++v) {
        if (v == g.s || !open[v]) continue;
        for (int d : dom[v])  // the closest one has exactly one dominator fewer than v
            if (dom[d].size() + 1 == dom[v].size()) idom[v] = d;
    }
    return idom;
}
// [endregion]

int main() {
    Input g = read_graph();
    print_idom(brute_idom(g));
}
