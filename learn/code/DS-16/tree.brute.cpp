#include <map>
#include "treeio.hpp"
int main() {
    TreeInput in = read_tree();
    for (auto [u, v] : in.asks) {
        std::map<int, int> seen;
        for (int w : walk_path(in, u, v)) ++seen[in.colour[w]];
        int lonely = 0;
        for (auto [c, k] : seen) lonely += k == 1;
        std::cout << seen.size() << ' ' << lonely << '\n';
    }
}
