#include <string>
#include "io.hpp"
#include "iterative.hpp"

int main() {
    Input g = read_graph();
    std::vector<int> order = reverse_postorder(g.out, g.s), pos(g.n, -1), idom(g.n, -1);
    std::vector<std::vector<int>> in(g.n);
    for (int i = 0; i < int(order.size()); ++i) pos[order[i]] = i;
    for (int v : order)
        for (int to : g.out[v]) in[to].push_back(v);
    idom[g.s] = g.s;
    auto meet = [&](int a, int b) {
        while (a != b) {
            while (pos[a] > pos[b]) a = idom[a];
            while (pos[b] > pos[a]) b = idom[b];
        }
        return a;
    };
    std::cout << "| pass |";
    for (int v : order)
        if (v != g.s) std::cout << " guess for " << v + 1 << " |";
    std::cout << "\n|---:|";
    for (std::size_t i = 1; i < order.size(); ++i) std::cout << "---:|";
    std::cout << '\n';
    int pass = 0;
    for (bool changed = true; changed;) {
        changed = false;
        std::cout << "| " << ++pass << " |";
        for (int v : order) {
            if (v == g.s) continue;
            int guess = -1;
            for (int p : in[v])
                if (idom[p] >= 0) guess = guess < 0 ? p : meet(guess, p);
            if (idom[v] != guess) idom[v] = guess, changed = true;
            std::cout << ' ' << guess + 1 << " |";
        }
        std::cout << '\n';
    }
}
