// Budget burst, teaching version: a union-find that keeps the total cost of every group at its root.
// Input: n m B, then n costs (each at most B), then m links a b. Output: the number of the first link after which
// some group costs more than B in total, or 0 if that never happens.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
// [region solve]
struct GroupSums {
    std::vector<int> parent, size;
    std::vector<long long> total;                           // total[r] is only meaningful while r is a root
    explicit GroupSums(const std::vector<long long>& cost)
        : parent(cost.size()), size(cost.size(), 1), total(cost) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    long long unite(int a, int b) {                         // returns the total of the group that now holds a and b
        a = find(a);
        b = find(b);
        if (a == b) return total[a];
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        total[a] += total[b];                               // the data of the absorbed root moves into the new root
        return total[a];
    }
};
// [endregion]

int main() {
    int n, m;
    long long B;
    std::cin >> n >> m >> B;
    std::vector<long long> cost(n + 1, 0);
    for (int i = 1; i <= n; ++i) std::cin >> cost[i];
    GroupSums groups(cost);
    int answer = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        std::cin >> a >> b;
        if (groups.unite(a, b) > B && answer == 0) answer = i;
    }
    std::cout << answer << "\n";
}
