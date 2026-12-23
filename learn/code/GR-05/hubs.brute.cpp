// Brute force: Prim on the full n x n table of costs.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    vector<long long> d(n, LLONG_MAX);
    vector<bool> in(n, false);
    d[0] = 0;
    long long t = 0;
    for (int it = 0; it < n; ++it) {
        int v = -1;
        for (int i = 0; i < n; ++i)
            if (!in[i] && (v < 0 || d[i] < d[v])) v = i;
        in[v] = true;
        t += d[v];
        for (int i = 0; i < n; ++i)
            if (!in[i]) d[i] = min(d[i], a[v] + a[i] + abs(v - i));
    }
    cout << t << "\n";
}
