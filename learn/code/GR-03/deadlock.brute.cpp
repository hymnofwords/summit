// Brute force: transitive closure of "waits for"; a cycle exists when some process can reach itself.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<char>> r(n + 1, vector<char>(n + 1, 0));
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; r[a][b] = 1; }
    for (int x = 1; x <= n; ++x) for (int a = 1; a <= n; ++a) for (int b = 1; b <= n; ++b) if (r[a][x] && r[x][b]) r[a][b] = 1;
    bool found = false;
    for (int v = 1; v <= n; ++v) if (r[v][v]) found = true;
    cout << (found ? "YES" : "NO") << "\n";
}
