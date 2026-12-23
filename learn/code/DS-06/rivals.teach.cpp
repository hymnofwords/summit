// First odd rivalry, teaching version: a union-find that remembers how each player's side differs from the root's.
// Input: n m, then m rivalries a b (a != b), added one at a time. Rivals must end up on opposite sides.
// Output: the number of the first rivalry after which the players can no longer be split into two sides, or 0.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
// [region solve]
struct ParityDSU {
    std::vector<int> parent, size, flip;                    // flip[x] = 0 if x is on the same side as parent[x], 1 if opposite
    explicit ParityDSU(int n) : parent(n + 1), size(n + 1, 1), flip(n + 1, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    // Returns {root, side of x relative to the root}; compresses the path and updates flip on the way.
    std::pair<int, int> find(int x) {
        if (parent[x] == x) return {x, 0};
        auto [root, side] = find(parent[x]);                // side of the old parent relative to the root
        flip[x] ^= side;                                    // now flip[x] is relative to the root directly
        parent[x] = root;
        return {root, flip[x]};
    }
    // Declares that a and b must be on different sides. Returns false if that contradicts what is known.
    bool separate(int a, int b) {
        auto [ra, sa] = find(a);
        auto [rb, sb] = find(b);
        if (ra == rb) return sa != sb;                      // same tree: they must already be opposite
        if (size[ra] < size[rb]) { std::swap(ra, rb); std::swap(sa, sb); }
        parent[rb] = ra;
        flip[rb] = sa ^ sb ^ 1;                             // makes a and b land on opposite sides
        size[ra] += size[rb];
        return true;
    }
};
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    ParityDSU dsu(n);
    int answer = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        std::cin >> a >> b;
        if (!dsu.separate(a, b) && answer == 0) answer = i;
    }
    std::cout << answer << "\n";
}
