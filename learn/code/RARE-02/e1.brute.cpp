#include <iostream>
#include <vector>
#include "io.hpp"
int main() {
    Input g = read_graph();
    auto count = [&](int closed) {
        std::vector<char> seen(g.n, 0);
        std::vector<int> todo;
        if (g.s != closed) seen[g.s] = 1, todo.push_back(g.s);
        for (std::size_t i = 0; i < todo.size(); ++i)
            for (int to : g.out[todo[i]])
                if (to != closed && !seen[to]) seen[to] = 1, todo.push_back(to);
        return std::make_pair(int(todo.size()), seen);
    };
    auto [all, open] = count(-1);
    int pick = -1, lost = 0;
    for (int v = 0; v < g.n; ++v) {
        if (v == g.s || !open[v]) continue;
        int now = all - count(v).first;
        if (now > lost) lost = now, pick = v;
    }
    std::cout << pick + 1 << ' ' << lost << '\n';
}
