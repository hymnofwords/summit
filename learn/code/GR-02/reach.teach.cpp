// Reachability in a directed graph, teaching version: a recursive depth-first search.
// Input: n m, then m directed edges a b (a to b). Loops and repeated edges may appear.
// Output: how many nodes can be reached from node 1 (node 1 counts) and the largest label among them.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
std::vector<std::vector<int>> adj;
std::vector<char> seen;
int reached = 0, largest = 0;

void visit(int v) {
    seen[v] = 1;                                   // mark on entry, so a cycle cannot send the search round again
    ++reached;
    largest = std::max(largest, v);
    for (int w : adj[v])
        if (!seen[w]) visit(w);
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    adj.assign(n + 1, {});
    seen.assign(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
    }
    visit(1);
    std::cout << reached << " " << largest << "\n";
}
