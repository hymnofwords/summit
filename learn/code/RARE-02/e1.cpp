#include "dom.hpp"
#include "io.hpp"

// [region solve]
// Which single station, other than the pump house, supplies the most stations on its own?
int main() {
    Input g = read_graph();
    std::vector<int> idom = dominators(g.out, g.s);
    std::vector<int> size = subtree_sizes(idom, g.s);
    int pick = -1;
    for (int v = 0; v < g.n; ++v)
        if (v != g.s && size[v] > 0 && (pick < 0 || size[v] > size[pick])) pick = v;
    if (pick < 0)
        std::cout << "0 0\n";  // the pump house reaches no other station
    else
        std::cout << pick + 1 << ' ' << size[pick] << '\n';
}
// [endregion]
