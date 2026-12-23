#include "io.hpp"
int main() {
    Input g = read_graph();
    auto reaches = [&](int from, int closed) {  // can `from` still reach the exit?
        std::vector<char> seen(g.n, 0);
        std::vector<int> todo;
        if (from != closed) seen[from] = 1, todo.push_back(from);
        for (std::size_t i = 0; i < todo.size(); ++i)
            for (int to : g.out[todo[i]])
                if (to != closed && !seen[to]) seen[to] = 1, todo.push_back(to);
        return bool(seen[g.s]);
    };
    std::vector<int> ans(g.n, -1);
    ans[g.s] = g.s;
    std::vector<std::vector<int>> need(g.n);
    for (int v = 0; v < g.n; ++v)
        if (reaches(v, -1))
            for (int d = 0; d < g.n; ++d)
                if (d != v && !reaches(v, d)) need[v].push_back(d);
    for (int v = 0; v < g.n; ++v)
        for (int d : need[v])
            if (need[d].size() + 1 == need[v].size()) ans[v] = d;
    print_idom(ans);
}
