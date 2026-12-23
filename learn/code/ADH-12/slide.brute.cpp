#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> start(n * m), goal(n * m);
    for (int& x : start) cin >> x;
    for (int i = 0; i < n * m; ++i) goal[i] = (i + 1) % (n * m);
    set<vector<int>> seen{start};
    queue<vector<int>> q;
    q.push(start);
    while (!q.empty()) {
        auto b = q.front();
        q.pop();
        if (b == goal) {
            cout << "YES\n";
            return 0;
        }
        int h = find(b.begin(), b.end(), 0) - b.begin();
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int d = 0; d < 4; ++d) {
            int r = h / m + dr[d], c = h % m + dc[d];
            if (r < 0 || r >= n || c < 0 || c >= m) continue;
            auto next = b;
            swap(next[h], next[r * m + c]);
            if (seen.insert(next).second) q.push(next);
        }
    }
    cout << "NO\n";
}
