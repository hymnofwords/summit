#include "closure.hpp"
#include "dagio.hpp"
int main() {
    Dag d = read_dag();
    for (char yes : reach_pairs(d.adj, d.asks)) std::cout << (yes ? "yes" : "no") << '\n';
    for (int c : reach_counts(d.adj)) std::cout << c << ' ';
    std::cout << '\n';
}
