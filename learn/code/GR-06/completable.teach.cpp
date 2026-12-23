// Completable tasks, teaching version: Kahn's algorithm counts how many tasks can ever be finished, even when the requirements form cycles.
// Input: n m, then m lines a b (task a must be finished before task b).
// Output: the number of tasks that can be finished.
#include <iostream>
#include <queue>
#include <vector>
// [region solve]
// waiting[v] = how many requirements of task v are still unfinished (its in-degree).
int countFinishable(int n, const std::vector<std::vector<int>>& after, std::vector<int> waiting) {
    std::queue<int> ready;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) ready.push(v);                 // no unfinished requirement: can start now
    int finished = 0;
    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        ++finished;
        for (int v : after[u])
            if (--waiting[v] == 0) ready.push(v);           // the last requirement of v has just been finished
    }
    return finished;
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
    std::cout << countFinishable(n, after, waiting) << "\n";
}
