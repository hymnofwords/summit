// Build plan, teaching version: a depth-first search from the target over its requirements; a task is printed when everything it needs has been printed.
// Input: n m t, then m lines a b (task a must be built before task b). The requirements contain no cycle.
// Output: first the number k of tasks in the plan, then the plan itself. Requirements of a task are visited in increasing order of number.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
std::vector<int> buildPlan(int n, int target, const std::vector<std::vector<int>>& needs) {
    std::vector<int> plan, next(n + 1, 0);                  // next[v] = how many of v's requirements have been tried
    std::vector<bool> seen(n + 1, false);
    std::vector<int> stack = {target};
    seen[target] = true;
    while (!stack.empty()) {
        int u = stack.back();
        if (next[u] < (int)needs[u].size()) {
            int v = needs[u][next[u]++];                    // the next requirement, smallest number first
            if (!seen[v]) seen[v] = true, stack.push_back(v);
        } else {
            plan.push_back(u);                              // everything u needs is already in the plan
            stack.pop_back();
        }
    }
    return plan;
}
// [endregion]

int main() {
    int n, m, t;
    std::cin >> n >> m >> t;
    std::vector<std::vector<int>> needs(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        needs[b].push_back(a);                              // a is a requirement of b
    }
    for (auto& list : needs) std::sort(list.begin(), list.end());
    std::vector<int> plan = buildPlan(n, t, needs);
    std::cout << plan.size() << "\n";
    for (size_t i = 0; i < plan.size(); ++i) std::cout << plan[i] << (i + 1 < plan.size() ? ' ' : '\n');
}
