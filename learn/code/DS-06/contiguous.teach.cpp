// Contiguous groups, teaching version: each group keeps its size, its smallest and its largest label.
// Input: n m q, then m links a b (labels 1..n), then q queries x.
// Output: for each query YES if the labels of x's group are consecutive numbers (largest - smallest + 1 = size), else NO.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
// [region solve]
struct Groups {
    std::vector<int> parent, size, low, high;
    explicit Groups(int n) : parent(n + 1), size(n + 1, 1), low(n + 1), high(n + 1) {
        std::iota(parent.begin(), parent.end(), 0);
        std::iota(low.begin(), low.end(), 0);               // a lone label is its own smallest and largest
        std::iota(high.begin(), high.end(), 0);
    }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        low[a] = std::min(low[a], low[b]);
        high[a] = std::max(high[a], high[b]);
    }
    bool consecutive(int x) {
        int r = find(x);
        return high[r] - low[r] + 1 == size[r];
    }
};
// [endregion]

int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    Groups groups(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        groups.unite(a, b);
    }
    while (q--) {
        int x;
        std::cin >> x;
        std::cout << (groups.consecutive(x) ? "YES" : "NO") << "\n";
    }
}
