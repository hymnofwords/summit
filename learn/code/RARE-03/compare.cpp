#include <iostream>
#include "check.hpp"
#include "equivalent.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    CutTree rough = flow_equivalent(in.n, in.edges), tree = gomory_hu(in.n, in.edges);
    std::cout << "version        edges (child-parent:value)                 removing edges gives minimum cuts?\n";
    for (const CutTree* t : {&rough, &tree}) {
        std::cout << (t == &rough ? "without swap   " : "with swap      ");
        for (int v = 1; v < in.n; ++v) std::cout << v << '-' << t->parent[v] << ':' << t->value[v] << "  ";
        std::cout << "   " << (is_cut_tree(*t, in.edges) ? "yes" : "no") << '\n';
    }
    bool same = all_pairs(rough) == all_pairs(tree);
    std::cout << "All 15 pair values equal: " << (same ? "yes" : "no") << '\n';
}
