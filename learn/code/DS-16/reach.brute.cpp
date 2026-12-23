#include <algorithm>
#include "dagio.hpp"
int main() {
    Dag d = read_dag();
    for (auto [s, t] : d.asks) std::cout << (search_from(d, s)[t] ? "yes" : "no") << '\n';
    for (int v = 0; v < static_cast<int>(d.adj.size()); ++v) {
        auto seen = search_from(d, v);
        std::cout << std::count(seen.begin(), seen.end(), 1) << ' ';
    }
    std::cout << '\n';
}
