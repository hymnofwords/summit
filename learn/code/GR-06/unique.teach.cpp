// Unique schedule, teaching version: take the reverse of the DFS finishing order, then check that every neighbouring pair of it is joined by a requirement.
// Input: n m, then m lines a b (task a must be finished before task b). The requirements contain no cycle.
// Output: YES if exactly one order respects all requirements, otherwise NO.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
// Depth-first search without recursion. Returns the tasks in reverse order of finishing, which is a valid order.
std::vector<int> orderByFinishing(int n, const std::vector<std::vector<int>>& after) {
    std::vector<int> finished, next(n + 1, 0);              // next[v] = how many of v's edges have been tried
    std::vector<bool> seen(n + 1, false);
    for (int start = 1; start <= n; ++start) {
        if (seen[start]) continue;
        std::vector<int> stack = {start};
        seen[start] = true;
        while (!stack.empty()) {
            int u = stack.back();
            if (next[u] < (int)after[u].size()) {
                int v = after[u][next[u]++];
                if (!seen[v]) seen[v] = true, stack.push_back(v);   // go deeper
            } else {
                finished.push_back(u);                      // every task after u is finished: u is finished
                stack.pop_back();
            }
        }
    }
    std::reverse(finished.begin(), finished.end());
    return finished;
}

bool onlyOneOrder(int n, const std::vector<std::vector<int>>& after) {
    std::vector<int> order = orderByFinishing(n, after);
    std::vector<int> mark(n + 1, -1);
    for (int i = 0; i + 1 < n; ++i) {
        for (int v : after[order[i]]) mark[v] = i;
        if (mark[order[i + 1]] != i) return false;          // no requirement joins two neighbours, so they can swap
    }
    return true;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> after(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        after[a].push_back(b);
    }
    std::cout << (onlyOneOrder(n, after) ? "YES" : "NO") << "\n";
}
