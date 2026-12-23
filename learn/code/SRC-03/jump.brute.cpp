#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) { long long x; cin >> x; int k = -1; for (int i = 0; i < n; i++) if (a[i] <= x) k = i; cout << k << '\n'; }
}
