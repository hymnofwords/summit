// Fewest strokes by breadth-first search over walls that never exceed the target.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> h(n);
    for (int& x : h) cin >> x;
    map<vector<int>, int> dist{{vector<int>(n, 0), 0}};
    queue<vector<int>> q;
    q.push(vector<int>(n, 0));
    while (!q.empty()) {
        vector<int> s = q.front(); q.pop();
        for (int l = 0; l < n; ++l) {
            vector<int> t = s;
            for (int r = l; r < n; ++r) {
                if (++t[r] > h[r]) break;
                if (!dist.count(t)) dist[t] = dist[s] + 1, q.push(t);
            }
        }
    }
    cout << dist.at(h) << '\n';
}
