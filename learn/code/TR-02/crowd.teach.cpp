// Busiest town, teaching version: count, for every town, the pairs of towns whose path goes through it.
// Input: n, then n - 1 lines a b.
// Output: the largest count and the smallest town that reaches it.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// A pair {a, b} of different towns "uses" v when v lies on the path from a to b, ends included.
// Pairs that use v: every pair with v as an end (n - 1 of them), plus every pair whose two towns sit in different
// pieces of the tree after v is removed.
pair<long long, int> busiest(int n, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), order = {1}, size(n + 1, 1);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
    pair<long long, int> best = {-1, 0};
    for (int v = 1; v <= n; ++v) {
        long long squares = 0;
        for (int c : g[v]) {
            long long piece = (c == parent[v]) ? n - size[v] : size[c];   // size of the piece that holds c
            squares += piece * piece;
        }
        long long across = ((long long)(n - 1) * (n - 1) - squares) / 2;  // pairs in different pieces
        long long uses = across + (n - 1);
        if (uses > best.first) best = {uses, v};            // strict: the smallest town wins ties
    }
    return best;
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
    auto [count, town] = busiest(n, g);
    cout << count << " " << town << "\n";
}
