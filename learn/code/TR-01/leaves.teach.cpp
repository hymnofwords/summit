// Shape of a rooted tree, teaching version.
// Input: n, then the n - 1 edges of a tree. The root is node 1.
// Output: the number of leaves (nodes with no child) and the largest number of children of any node.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
struct Shape { int leaves; int widest; };

Shape branching(int n, const vector<pair<int, int>>& edges) {
    vector<int> degree(n + 1, 0);
    for (auto [a, b] : edges) { ++degree[a]; ++degree[b]; }
    Shape s{0, 0};
    for (int v = 1; v <= n; ++v) {
        int children = v == 1 ? degree[v] : degree[v] - 1;   // every node but the root spends one edge on its parent
        if (children == 0) ++s.leaves;
        s.widest = max(s.widest, children);
    }
    return s;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> edges(n - 1);
    for (auto& e : edges) cin >> e.first >> e.second;
    Shape s = branching(n, edges);
    cout << s.leaves << " " << s.widest << "\n";
}
