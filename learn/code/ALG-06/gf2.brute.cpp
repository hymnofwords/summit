#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> mask(n), rhs(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int v;
            cin >> v;
            mask[i] |= v << j;
        }
        cin >> rhs[i];
    }
    ll count = 0;
    for (int x = 0; x < (1 << m); ++x) {
        bool ok = true;
        for (int i = 0; i < n; ++i) ok &= (__builtin_popcount(mask[i] & x) & 1) == rhs[i];
        count += ok;
    }
    cout << count << "\n";
}
