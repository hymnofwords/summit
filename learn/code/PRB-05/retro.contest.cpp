#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// game on a directed graph: the player to move follows an arc; with no arc to follow they lose
// returns W, L or D (draw: neither side can force the end) for every start vertex
string solveGame(int n, const vector<pair<int, int>>& arcs) {
    vector<vector<int>> back(n);
    vector<int> left(n, 0);
    for (auto [a, b] : arcs) back[b].push_back(a), ++left[a];
    string result(n, 'D');
    queue<int> q;
    for (int v = 0; v < n; ++v)
        if (left[v] == 0) result[v] = 'L', q.push(v);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int u : back[v]) {
            if (result[u] != 'D') continue;
            if (result[v] == 'L') result[u] = 'W', q.push(u);            // one losing reply is enough
            else if (--left[u] == 0) result[u] = 'L', q.push(u);         // every reply wins for the opponent
        }
    }
    return result;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> a(m);
    for (auto& [x, y] : a) cin >> x >> y;
    cout << solveGame(n, a) << "\n";
}
