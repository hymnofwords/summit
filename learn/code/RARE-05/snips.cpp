// The edge-count tests, run on a few graphs.
#include <iostream>

// [region bound]
// false = certainly not planar. true = the count alone cannot say.
// For a simple graph. two_sided = it has no triangle (for example, it is bipartite).
bool count_allows_planar(long long vertices, long long edges, bool two_sided = false) {
    if (vertices < 3) return true;
    return edges <= (two_sided ? 2 * vertices - 4 : 3 * vertices - 6);
}
// [endregion]

int main() {
    struct Case { const char* name; long long v, e; bool two_sided; };
    for (Case c : {Case{"five houses all joined (K5)", 5, 10, false}, Case{"three to three (K33), plain test", 6, 9, false},
                   Case{"three to three (K33), no-triangle test", 6, 9, true}, Case{"K5 with a tail of five more vertices", 10, 15, false},
                   Case{"one edge", 2, 1, false}})
        std::cout << c.name << ": V=" << c.v << " E=" << c.e << " -> "
                  << (count_allows_planar(c.v, c.e, c.two_sided) ? "not ruled out" : "not planar") << '\n';
}
