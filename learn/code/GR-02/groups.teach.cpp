// Friend groups, teaching version: label every group with one search each.
// Input: n m, then m friendships a b (undirected; loops and repeated pairs may appear).
// Output: the size of the largest group, and how many people have no friend but themselves (groups of size 1).
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
std::vector<std::vector<int>> adj;
std::vector<int> label;                            // label[v] = number of the group of v, 0 = not found yet

int fill(int start, int id) {                      // returns the size of the group that contains start
    std::vector<int> stack = {start};
    label[start] = id;
    int size = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        ++size;
        for (int w : adj[v])
            if (label[w] == 0) { label[w] = id; stack.push_back(w); }
    }
    return size;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    adj.assign(n + 1, {});
    label.assign(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int groups = 0, biggest = 0, alone = 0;
    for (int v = 1; v <= n; ++v)
        if (label[v] == 0) {
            int size = fill(v, ++groups);
            biggest = std::max(biggest, size);
            if (size == 1) ++alone;
        }
    std::cout << biggest << " " << alone << "\n";
}
