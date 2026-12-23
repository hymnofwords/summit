// One cancellation, teaching version: try lowering the in-degree of each task by one, and run Kahn's algorithm each time.
// Input: n m, then m lines a b (task a must be finished before task b). Self-loops and repeated lines are allowed.
// Output: YES if cancelling at most one requirement leaves an order that respects all the others, otherwise NO.
#include <iostream>
#include <vector>
// [region solve]
bool hasOrder(int n, const std::vector<std::vector<int>>& after, std::vector<int> waiting) {
    std::vector<int> ready;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) ready.push_back(v);
    for (size_t i = 0; i < ready.size(); ++i)
        for (int v : after[ready[i]])
            if (--waiting[v] == 0) ready.push_back(v);
    return (int)ready.size() == n;                          // every task was reached: no cycle
}

bool fixableByOne(int n, const std::vector<std::vector<int>>& after, std::vector<int> waiting) {
    if (hasOrder(n, after, waiting)) return true;           // nothing to cancel
    for (int v = 1; v <= n; ++v) {
        if (waiting[v] == 0) continue;
        --waiting[v];                                       // pretend one requirement into v is cancelled
        bool ok = hasOrder(n, after, waiting);
        ++waiting[v];
        if (ok) return true;
    }
    return false;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> after(n + 1);
    std::vector<int> waiting(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        after[a].push_back(b);
        ++waiting[b];
    }
    std::cout << (fixableByOne(n, after, waiting) ? "YES" : "NO") << "\n";
}
