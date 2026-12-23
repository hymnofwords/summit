#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> p(n), goal(n);
    for (int& x : p) cin >> x, --x;
    iota(goal.begin(), goal.end(), 0);
    map<vector<int>, int> dist{{p, 0}};
    queue<vector<int>> q;
    q.push(p);
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                auto u = v;
                swap(u[i], u[j]);
                if (!dist.count(u)) dist[u] = dist[v] + 1, q.push(u);
            }
    }
    cout << dist[goal] << "\n";
}
