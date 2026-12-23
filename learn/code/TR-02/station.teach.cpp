// Fire station, teaching version: the best place for one station is the middle of the longest path between marked towns.
// Input: n, then n flags (1 = marked town, at least one), then n - 1 lines a b.
// Output: the smallest possible distance from the station to the farthest marked town.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
vector<int> distances(int from, const vector<vector<int>>& g) {
    vector<int> dist(g.size(), -1);
    vector<int> q = {from};
    dist[from] = 0;
    for (size_t i = 0; i < q.size(); ++i)
        for (int v : g[q[i]])
            if (dist[v] < 0) dist[v] = dist[q[i]] + 1, q.push_back(v);
    return dist;
}

// The marked town farthest from `from`.
int farthestMarked(const vector<int>& dist, const vector<int>& marked) {
    int best = -1;
    for (int v = 1; v < (int)dist.size(); ++v)
        if (marked[v] && (best < 0 || dist[v] > dist[best])) best = v;
    return best;
}

int bestWorstDistance(const vector<int>& marked, const vector<vector<int>>& g) {
    int start = 1;
    while (!marked[start]) ++start;                         // any marked town
    int a = farthestMarked(distances(start, g), marked);    // one end of the longest path between marked towns
    vector<int> da = distances(a, g);
    int b = farthestMarked(da, marked);                     // the other end
    int D = da[b];                                          // distance between the two farthest marked towns
    return (D + 1) / 2;                                     // stand in the middle of that path
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> marked(n + 1, 0);
    for (int v = 1; v <= n; ++v) cin >> marked[v];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << bestWorstDistance(marked, g) << "\n";
}
