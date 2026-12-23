#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> g(n + 1);
    while (m--) {
        int a, b;
        char c;
        cin >> a >> b >> c;
        g[a].push_back({b, c == 'B'});
    }
    vector<array<int, 2>> d(n + 1, {-1, -1});
    queue<pair<int, int>> q;                      // state: town and colour of the last road
    d[1] = {0, 0};
    q.push({1, 0}), q.push({1, 1});
    while (!q.empty()) {
        auto [v, last] = q.front();
        q.pop();
        if (v == n) { cout << d[v][last] << "\n"; return 0; }
        for (auto [u, colour] : g[v]) {
            bool first = d[v][last] == 0;
            if ((first || colour != last) && d[u][colour] < 0) d[u][colour] = d[v][last] + 1, q.push({u, colour});
        }
    }
    cout << -1 << "\n";
}
