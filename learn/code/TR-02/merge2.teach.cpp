// Joining two networks, teaching version: the best new road joins the middles of the two longest paths.
// Input: n, then n - 2 lines a b. The roads form exactly two separate trees on the n towns.
// Output: the smallest possible length (in roads) of the longest path after adding one road between the two trees.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// Longest path (in roads) of the tree that contains `start`; every town of that tree is marked in `seen`.
int longestPath(int start, const vector<vector<int>>& g, vector<bool>& seen) {
    vector<int> dist(g.size(), -1);
    auto farthest = [&](int from) {                         // breadth-first search; returns the last town reached
        fill(dist.begin(), dist.end(), -1);
        vector<int> q = {from};
        dist[from] = 0;
        for (size_t i = 0; i < q.size(); ++i)
            for (int v : g[q[i]])
                if (dist[v] < 0) dist[v] = dist[q[i]] + 1, q.push_back(v);
        for (int v : q) seen[v] = true;
        return q.back();
    };
    int a = farthest(start);
    int b = farthest(a);
    return dist[b];
}

int bestJoin(int n, const vector<vector<int>>& g) {
    vector<bool> seen(n + 1, false);
    int dA = longestPath(1, g, seen);
    int other = 1;
    while (seen[other]) ++other;                            // any town of the second tree
    int dB = longestPath(other, g, seen);
    // The new road joins the middle of one longest path to the middle of the other.
    // Reaching the far end of either tree through it costs ceil(D / 2) + 1 + ceil(D' / 2).
    return max({dA, dB, (dA + 1) / 2 + 1 + (dB + 1) / 2});
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i + 2 < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << bestJoin(n, g) << "\n";
}
