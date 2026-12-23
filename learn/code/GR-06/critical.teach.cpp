// Critical tasks, teaching version: earliest times forwards, latest times backwards, in an order where every task comes after its requirements.
// Input: n m, then the n durations, then m lines a b (task a must be finished before task b). The requirements contain no cycle.
// Output: the length of the whole project, and the number of tasks that have no slack.
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
struct Plan {
    long long length;
    int critical;
};

Plan analyse(int n, const std::vector<long long>& days, const std::vector<std::vector<int>>& after, std::vector<int> waiting) {
    std::vector<int> order;                                 // Kahn: every task appears after all its requirements
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) order.push_back(v);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : after[order[i]])
            if (--waiting[v] == 0) order.push_back(v);

    std::vector<long long> start(n + 1, 0), finish(n + 1, 0);
    long long length = 0;
    for (int u : order) {                                   // forwards: a task starts when its last requirement ends
        finish[u] = start[u] + days[u];
        length = std::max(length, finish[u]);
        for (int v : after[u]) start[v] = std::max(start[v], finish[u]);
    }
    std::vector<long long> lateFinish(n + 1, length);
    for (int i = n - 1; i >= 0; --i) {                      // backwards: a task must end before the next one has to start
        int u = order[i];
        for (int v : after[u]) lateFinish[u] = std::min(lateFinish[u], lateFinish[v] - days[v]);
    }
    int critical = 0;
    for (int v = 1; v <= n; ++v)
        if (lateFinish[v] == finish[v]) ++critical;         // no slack: it cannot move without moving the end
    return {length, critical};
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> days(n + 1);
    for (int v = 1; v <= n; ++v) std::cin >> days[v];
    std::vector<std::vector<int>> after(n + 1);
    std::vector<int> waiting(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        after[a].push_back(b);
        ++waiting[b];
    }
    Plan p = analyse(n, days, after, waiting);
    std::cout << p.length << " " << p.critical << "\n";
}
