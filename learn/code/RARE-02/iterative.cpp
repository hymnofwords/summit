#include "io.hpp"
#include "iterative.hpp"

int main() {
    Input g = read_graph();
    print_idom(iterative_dominators(g.out, g.s));
}
