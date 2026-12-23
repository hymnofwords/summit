// Undo stack, teaching version: union by size WITHOUT path compression, so every unite can be taken back.
// Input: n q, then q operations.
//   U a b : join the groups of a and b (a record is kept even when they already were together).
//   Z     : undo the most recent U that has not been undone yet (nothing if there is none).
//   S a b : print YES if a and b are in the same group now, otherwise NO.
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>
// [region solve]
struct RollbackDSU {
    std::vector<int> parent, size;
    std::vector<std::pair<int, int>> history;               // (root that was hung under another, the other root), or (0, 0) for "nothing happened"
    explicit RollbackDSU(int n) : parent(n + 1), size(n + 1, 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) const {                                 // no compression: it would change the tree in ways undo cannot reverse
        while (parent[x] != x) x = parent[x];
        return x;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) { history.push_back({0, 0}); return; }
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        history.push_back({b, a});
    }
    void undo() {
        if (history.empty()) return;
        auto [child, root] = history.back();
        history.pop_back();
        if (child == 0) return;
        parent[child] = child;
        size[root] -= size[child];
    }
};
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    RollbackDSU dsu(n);
    while (q--) {
        std::string op;
        std::cin >> op;
        if (op == "U") {
            int a, b;
            std::cin >> a >> b;
            dsu.unite(a, b);
        } else if (op == "Z") {
            dsu.undo();
        } else {
            int a, b;
            std::cin >> a >> b;
            std::cout << (dsu.find(a) == dsu.find(b) ? "YES" : "NO") << "\n";
        }
    }
}
