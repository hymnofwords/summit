// Parent array, teaching version.
// Input: n (1 <= n <= 2*10^5), then n - 1 numbers p_2 .. p_n with 1 <= p_i < i: the parent of node i in a tree rooted at node 1.
// Output: the number of leaves (nodes with no child; a single-node tree has 1 leaf), the height (most edges on a path down from the root),
// and the width (most nodes at the same depth).
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
int main() {
    int n;
    std::cin >> n;
    std::vector<int> parent(n + 1, 0), depth(n + 1, 0);
    std::vector<std::vector<int>> children(n + 1);               // the same tree as lists of children
    for (int i = 2; i <= n; ++i) {
        std::cin >> parent[i];
        children[parent[i]].push_back(i);
        depth[i] = depth[parent[i]] + 1;                         // the parent has a smaller number, so its depth is already known
    }
    int leaves = 0, height = 0;
    std::vector<int> atDepth(n + 1, 0);
    for (int v = 1; v <= n; ++v) {
        if (children[v].empty()) ++leaves;
        height = std::max(height, depth[v]);
        ++atDepth[depth[v]];
    }
    std::cout << leaves << " " << height << " " << *std::max_element(atDepth.begin(), atDepth.end()) << "\n";
}
// [endregion]
