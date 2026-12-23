// Knights and liars, teaching version: same/different statements with a parity union-find.
// Input: n m, then m statements a b t: t = 0 means a and b are of the same kind, t = 1 means different kinds
// (each person is a knight or a liar; a statement may repeat or name the same person twice).
// Output: the number of ways to choose a kind for every person that fits all statements, modulo 998244353.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
// [region solve]
const long long MOD = 998244353;

struct ParityDSU {
    std::vector<int> parent, size, flip;
    int groups;
    explicit ParityDSU(int n) : parent(n + 1), size(n + 1, 1), flip(n + 1, 0), groups(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    std::pair<int, int> find(int x) {
        if (parent[x] == x) return {x, 0};
        auto [root, side] = find(parent[x]);
        flip[x] ^= side;
        parent[x] = root;
        return {root, flip[x]};
    }
    // t = 0: same kind, t = 1: different kinds. Returns false on a contradiction.
    bool relate(int a, int b, int t) {
        auto [ra, sa] = find(a);
        auto [rb, sb] = find(b);
        if (ra == rb) return (sa ^ sb) == t;
        if (size[ra] < size[rb]) std::swap(ra, rb);
        parent[rb] = ra;
        flip[rb] = sa ^ sb ^ t;
        size[ra] += size[rb];
        --groups;
        return true;
    }
};

long long countAssignments(int n, const std::vector<std::vector<int>>& statements) {
    ParityDSU dsu(n);
    for (const auto& s : statements)
        if (!dsu.relate(s[0], s[1], s[2])) return 0;
    long long ways = 1;
    for (int i = 0; i < dsu.groups; ++i) ways = ways * 2 % MOD;   // each group has two possible kinds for its root
    return ways;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> statements(m, std::vector<int>(3));
    for (auto& s : statements) std::cin >> s[0] >> s[1] >> s[2];
    std::cout << countAssignments(n, statements) << "\n";
}
