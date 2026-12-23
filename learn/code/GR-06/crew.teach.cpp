// Peak crew, teaching version: work in waves; wave 1 holds the tasks with no requirement, and the next wave holds the tasks whose requirements all lie in earlier waves.
// Input: n m, then m lines a b (task a must be finished before task b). The requirements contain no cycle.
// Output: the largest number of tasks in one wave.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
int largestWave(int n, const std::vector<std::vector<int>>& after, std::vector<int> waiting) {
    std::vector<int> wave;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) wave.push_back(v);             // wave 1: nothing to wait for
    int widest = 0;
    while (!wave.empty()) {
        widest = std::max(widest, (int)wave.size());
        std::vector<int> next;
        for (int u : wave)
            for (int v : after[u])
                if (--waiting[v] == 0) next.push_back(v);   // v was waiting only for tasks of this wave or earlier
        wave = next;
    }
    return widest;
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
    std::cout << largestWave(n, after, waiting) << "\n";
}
