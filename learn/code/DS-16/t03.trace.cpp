#include <bitset>
#include <cstdio>
#include <string>
#include "sums.hpp"
int main() {
    // rows of the closure for edges 0->1, 0->2, 1->3, 2->3, 3->4 (0-indexed, printed as A..E)
    std::vector<std::vector<int>> adj{{1, 2}, {3}, {3}, {4}, {}};
    std::vector<std::bitset<5>> row(5);
    std::printf("| Vertex handled | OR of its children | Its row, columns A B C D E | Count |\n|---|---|---|---:|\n");
    for (int v = 4; v >= 0; --v) {
        std::string from;
        row[v][v] = 1;
        for (int w : adj[v]) {
            row[v] |= row[w];
            from += std::string(1, char('A' + w)) + " ";
        }
        std::string bits;
        for (int c = 0; c < 5; ++c) bits += row[v][c] ? "1 " : "0 ";
        std::printf("| %c | %s| %s| %zu |\n", 'A' + v, from.empty() ? "none " : from.c_str(), bits.c_str(), row[v].count());
    }
    // bounded subset sum: 3 stamps of value 5 and 2 of value 7, target 30
    std::vector<std::pair<int, int>> kinds{{5, 3}, {7, 2}};
    std::printf("\n| Bundle | Stands for | Totals reachable after it (up to 30) |\n|---|---|---|\n");
    std::bitset<31> can;
    can[0] = 1;
    for (const Bundle& b : split(kinds, 30)) {
        can |= can << b.weight;
        std::string list;
        for (int s = 0; s <= 30; ++s)
            if (can[s]) list += std::to_string(s) + " ";
        std::printf("| %d | %d x %d | %s|\n", b.weight, b.pieces, kinds[b.kind].first, list.c_str());
    }
}
