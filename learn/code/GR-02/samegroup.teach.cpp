// Same group or not, teaching version: label the groups once, then answer each question with one comparison.
// Input: n m q, then m friendships a b, then q questions a b.
// Output: for every question YES if a and b are in the same group, otherwise NO.
#include <iostream>
#include <vector>
// [region solve]
std::vector<std::vector<int>> adj;
std::vector<int> label;

void spread(int v, int id) {
    label[v] = id;
    for (int w : adj[v])
        if (label[w] == 0) spread(w, id);
}
// [endregion]

int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    adj.assign(n + 1, {});
    label.assign(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    int groups = 0;
    for (int v = 1; v <= n; ++v)
        if (label[v] == 0) spread(v, ++groups);
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        std::cout << (label[a] == label[b] ? "YES" : "NO") << "\n";
    }
}
