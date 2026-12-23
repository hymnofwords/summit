// Centre of a tree, teaching version: two breadth-first passes find a longest path, and its middle is the centre.
// Input: n, then n - 1 lines a b (a road between towns a and b).
// Output: the centre town (one number), or the two centre towns in increasing order when the longest path has an odd number of roads.
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;
// [region solve]
// Walks outwards from `from`. dist[v] = roads from `from` to v, parent[v] = the town before v on that walk.
void walk(int from, const vector<vector<int>>& g, vector<int>& dist, vector<int>& parent) {
    fill(dist.begin(), dist.end(), -1);
    queue<int> q;
    dist[from] = 0;
    parent[from] = 0;
    q.push(from);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u])
            if (dist[v] < 0) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
            }
    }
}

int farthest(const vector<int>& dist) {
    int best = 1;
    for (int v = 1; v < (int)dist.size(); ++v)
        if (dist[v] > dist[best]) best = v;
    return best;
}

vector<int> centres(int n, const vector<vector<int>>& g) {
    vector<int> dist(n + 1), parent(n + 1);
    walk(1, g, dist, parent);
    int a = farthest(dist);                                 // first end of a longest path
    walk(a, g, dist, parent);
    int b = farthest(dist);                                 // second end
    int D = dist[b];                                        // length of the longest path
    vector<int> path;                                       // the path from b back to a
    for (int v = b; v != 0; v = parent[v]) path.push_back(v);
    vector<int> mid = {path[D / 2]};
    if (D % 2 == 1) mid.push_back(path[D / 2 + 1]);         // an odd number of roads: two middle towns
    sort(mid.begin(), mid.end());
    return mid;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<int> c = centres(n, g);
    for (size_t i = 0; i < c.size(); ++i) cout << c[i] << (i + 1 < c.size() ? " " : "\n");
}
