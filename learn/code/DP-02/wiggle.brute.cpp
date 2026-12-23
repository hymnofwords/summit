// Brute force: try every filling.
#include <bits/stdc++.h>
using namespace std;
int n, m, d;
vector<int> a, b;
long long rec(int i) {
    if (i == n) return 1;
    long long total = 0;
    for (int v = 1; v <= m; ++v) {
        if (a[i] && a[i] != v) continue;
        if (i > 0 && abs(b[i - 1] - v) > d) continue;
        b[i] = v;
        total += rec(i + 1);
    }
    return total;
}
int main() {
    cin >> n >> m >> d;
    a.resize(n), b.resize(n);
    for (auto& x : a) cin >> x;
    cout << rec(0) % 998244353 << "\n";
}
