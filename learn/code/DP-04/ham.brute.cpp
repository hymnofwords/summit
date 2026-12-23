#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    vector<vector<long long>> a(n, vector<long long>(n, 0));
    for (auto [x, y] : e) ++a[x][y];
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long total = 0;
    do {
        if (p[0] != 0 || p[n - 1] != n - 1) continue;
        long long ways = 1;
        for (int i = 0; i + 1 < n; ++i) ways *= a[p[i]][p[i + 1]];
        total += ways;
    } while (next_permutation(p.begin(), p.end()));
    cout << total % 1000000007 << "\n";
}
