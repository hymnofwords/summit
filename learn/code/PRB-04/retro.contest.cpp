#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// a token on any directed graph; a player with no move loses. W, L or D (draw) for the player to move at each vertex
string solveGame(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> back(n);
    vector<int> open(n, 0);                                 // moves not yet known to be bad
    for (auto [a, b] : edges) back[b].push_back(a), ++open[a];
    string result(n, 'D');
    queue<int> q;
    for (int v = 0; v < n; ++v)
        if (open[v] == 0) result[v] = 'L', q.push(v);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int from : back[v]) {
            if (result[from] != 'D') continue;
            if (result[v] == 'L') result[from] = 'W', q.push(from);          // one good move is enough
            else if (--open[from] == 0) result[from] = 'L', q.push(from);    // every move gives W away
        }
    }
    return result;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    cout << solveGame(n, e) << "\n";
}
