#include "dom.hpp"
#include "io.hpp"

int main() {
    Input g = read_graph();
    print_idom(dominators(g.out, g.s));
}
