// Brute force: recursion over every route from the root.
#include <bits/stdc++.h>
using namespace std;
int n;
vector<long long> val;
vector<vector<int>> g;
long long best = LLONG_MIN;
void go(int u, int p, long long sum) {
    sum += val[u];
    best = max(best, sum);
    for (int v : g[u])
        if (v != p) go(v, u, sum);
}
int main() {
    cin >> n;
    val.assign(n + 1, 0);
    g.assign(n + 1, {});
    for (int v = 1; v <= n; ++v) cin >> val[v];
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    go(1, 0, 0);
    cout << best << "\n";
}
