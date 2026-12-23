// Pairs in step, teaching version: count pairs of towns whose distance is a multiple of 3.
// Input: n, then n - 1 lines a b.
// Output: the number of unordered pairs of different towns whose distance is divisible by 3.
#include <array>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// reach[v][r] = number of towns in the subtree of v whose distance from v leaves remainder r when divided by 3.
// Children are merged into v one at a time. Before a child is added, reach[v] already counts v and the earlier children.
long long pairsInStep(int n, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), order = {1};
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);
    vector<array<long long, 3>> reach(n + 1, array<long long, 3>{1, 0, 0});    // a town alone: itself at distance 0
    long long pairs = 0;
    for (int i = n - 1; i > 0; --i) {
        int c = order[i], v = parent[c];
        array<long long, 3> fromV = reach[c];               // seen from v the child's towns are one road further
        array<long long, 3> shifted = {fromV[2], fromV[0], fromV[1]};
        for (int r = 0; r < 3; ++r)                         // pairs whose path joins at v: (earlier part) + (this child)
            pairs += reach[v][r] * shifted[(3 - r) % 3];
        for (int r = 0; r < 3; ++r) reach[v][r] += shifted[r];
    }
    return pairs;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << pairsInStep(n, g) << "\n";
}
