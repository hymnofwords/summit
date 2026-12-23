// Visit order of a depth-first search, teaching version.
// Input: n m, then m undirected edges (loops and repeated edges may appear).
// Output: line 1 = the nodes in the order they are entered, line 2 = the order they are finished.
// The search starts at node 1 and always takes the smallest unvisited neighbour first.
#include <algorithm>
#include <iostream>
#include <vector>
// [region solve]
std::vector<std::vector<int>> adj;
std::vector<char> seen;
std::vector<int> entered, finished;

void visit(int v) {
    seen[v] = 1;
    entered.push_back(v);                          // preorder: written when the search arrives
    for (int w : adj[v])                           // the lists are sorted, so this is the smallest first
        if (!seen[w]) visit(w);
    finished.push_back(v);                         // postorder: written when every neighbour is done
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
        adj[b].push_back(a);
    }
    for (auto& list : adj) std::sort(list.begin(), list.end());
    visit(1);
    for (size_t i = 0; i < entered.size(); ++i) std::cout << entered[i] << (i + 1 < entered.size() ? " " : "\n");
    for (size_t i = 0; i < finished.size(); ++i) std::cout << finished[i] << (i + 1 < finished.size() ? " " : "\n");
}
