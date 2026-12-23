// Brute force: Floyd-Warshall distances between all pairs, then the nearest well for every village.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, k;
    long long d;
    cin >> n >> m >> k >> d;
    vector<int> wells(k);
    for (int& x : wells) cin >> x;
    const long long INF = 1e15;
    vector<vector<long long>> f(n + 1, vector<long long>(n + 1, INF));
    for (int i = 1; i <= n; ++i) f[i][i] = 0;
    for (int i = 0; i < m; ++i) { int a, b; cin >> a >> b; if (a != b) f[a][b] = f[b][a] = 1; }
    for (int x = 1; x <= n; ++x) for (int a = 1; a <= n; ++a) for (int b = 1; b <= n; ++b) f[a][b] = min(f[a][b], f[a][x] + f[x][b]);
    int answer = 0;
    for (int v = 1; v <= n; ++v) {
        long long best = INF;
        for (int s : wells) best = min(best, f[s][v]);
        if (best <= d) ++answer;
    }
    cout << answer << "\n";
}
