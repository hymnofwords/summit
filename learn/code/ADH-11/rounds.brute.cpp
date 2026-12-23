#include <algorithm>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>
// Breadth-first search: one step applies any set of disjoint swaps.
static void apply(std::vector<int> a, std::vector<bool>& used, int from, std::set<std::vector<int>>& out) {
    out.insert(a);
    int n = static_cast<int>(a.size());
    for (int i = from; i < n; ++i) {
        if (used[i]) continue;
        for (int j = i + 1; j < n; ++j) {
            if (used[j]) continue;
            used[i] = used[j] = true;
            std::swap(a[i], a[j]);
            apply(a, used, i + 1, out);
            std::swap(a[i], a[j]);
            used[i] = used[j] = false;
        }
    }
}
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n), home(n);
    for (int& v : a) std::cin >> v;
    std::iota(home.begin(), home.end(), 1);
    std::set<std::vector<int>> now{a};
    int steps = 0;
    while (!now.count(home)) {
        std::set<std::vector<int>> next;
        for (const auto& s : now) {
            std::vector<bool> used(n, false);
            apply(s, used, 0, next);
        }
        now = next;
        ++steps;
    }
    std::cout << steps << '\n';
}
