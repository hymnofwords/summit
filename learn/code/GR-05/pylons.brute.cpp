// Brute force: Kruskal on the list of all pairs.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];
    vector<array<long long, 3>> e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) e.push_back({llabs(x[i] - x[j]) + llabs(y[i] - y[j]), i, j});
    sort(e.begin(), e.end());
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int v) { return p[v] == v ? v : p[v] = f(p[v]); };
    long long t = 0;
    for (auto [w, a, b] : e)
        if (f(a) != f(b)) p[f(a)] = f(b), t += w;
    cout << t << "\n";
}
