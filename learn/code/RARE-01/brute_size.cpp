#include "blossom.hpp"
#include "read.hpp"

int main() {
    Graph g = read_graph();
    Blossom solver(g);
    std::cout << solver.solve() << '\n';
}
