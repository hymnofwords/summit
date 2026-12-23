#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> start(n);
    for (auto& x : start) scanf("%d", &x);
    map<vector<int>, int> dist;                              // breadth-first search over the real operation
    queue<vector<int>> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        vector<int> v = q.front(); q.pop();
        if (count(v.begin(), v.end(), v[0]) == n) { printf("%d\n", dist[v]); return 0; }
        for (int skip = 0; skip < n; ++skip) {
            vector<int> w = v;
            for (int j = 0; j < n; ++j) if (j != skip) ++w[j];
            if (!dist.count(w)) { dist[w] = dist[v] + 1; q.push(w); }
        }
    }
}
